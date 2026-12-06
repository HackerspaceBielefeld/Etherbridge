/**
* @file     HttpServer.cpp
* @brief    Minimal HTTP/1.1 server, see HttpServer.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.1 - Uploads (body streamed to the handler), query string.
*           1.0 - Initial version.
*/

#include "Net/HttpServer.hpp"

#include <cstring>

namespace Net
{

namespace
{
constexpr uint16_t chunkSize = 1024;            // per write(), half of the socket TX buffer
constexpr uint32_t maxContentLength = 0x00FFFFFFu;  // parser limit (16 MB), larger values are cut
constexpr uint16_t minUploadBuffer = 256;       // request buffer left behind the headers of an upload

char lower(char c)
{
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

/// Case-insensitive prefix compare.
bool startsWithNoCase(const char * s, const char * end, const char * prefix)
{
    for(; *prefix != '\0'; s++, prefix++)
    {
        if(s >= end || lower(*s) != *prefix)
        {
            return false;
        }
    }
    return true;
}

const char * statusText(uint16_t status)
{
    switch(status)
    {
        case 200: return "OK";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 408: return "Request Timeout";
        case 413: return "Payload Too Large";
        default:  return "Internal Server Error";
    }
}

/// Appends to a fixed buffer, keeps track of overflow.
struct Writer
{
    char * buf;
    uint16_t cap;
    uint16_t len = 0;
    bool overflow = false;

    void put(const char * s, size_t n)
    {
        if(overflow || n > static_cast<size_t>(cap - len))
        {
            overflow = true;
            return;
        }
        std::memcpy(&buf[len], s, n);
        len = static_cast<uint16_t>(len + n);
    }
    void put(const char * s) { put(s, std::strlen(s)); }
    void put(uint32_t v)
    {
        char digits[10];
        uint8_t n = 0;
        do
        {
            digits[n++] = static_cast<char>('0' + v % 10);
            v /= 10;
        } while(v != 0);
        while(n > 0)
        {
            put(&digits[--n], 1);
        }
    }
};
} // namespace

// ---- request / response -------------------------------------------------------

bool HttpRequest::pathIs(const char * p) const
{
    const size_t n = std::strlen(p);
    return n == pathLength && std::memcmp(path, p, n) == 0;
}

bool HttpRequest::queryParam(const char * name, const char *& value, uint16_t & length) const
{
    const size_t n = std::strlen(name);
    const char * p = query;
    const char * const end = query + queryLength;
    while(p != nullptr && p < end)
    {
        const char * amp = static_cast<const char *>(std::memchr(p, '&', static_cast<size_t>(end - p)));
        const char * itemEnd = amp != nullptr ? amp : end;
        if(static_cast<size_t>(itemEnd - p) > n && std::memcmp(p, name, n) == 0 && p[n] == '=')
        {
            value = p + n + 1;
            length = static_cast<uint16_t>(itemEnd - value);
            return true;
        }
        p = amp != nullptr ? amp + 1 : nullptr;
    }
    return false;
}

void HttpResponse::setBody(const uint8_t * data, uint16_t len, bool gzipEncoded)
{
    constBody = data;
    constLength = len;
    gzip = gzipEncoded;
}

bool HttpResponse::print(const char * text, size_t len)
{
    Writer w{buffer, capacity, length, overflow};
    w.put(text, len);
    length = w.len;
    overflow = w.overflow;
    return !overflow;
}

bool HttpResponse::print(const char * text)
{
    return print(text, std::strlen(text));
}

bool HttpResponse::print(uint32_t value)
{
    Writer w{buffer, capacity, length, overflow};
    w.put(value);
    length = w.len;
    overflow = w.overflow;
    return !overflow;
}

bool HttpResponse::print(const Ip4 & ip)
{
    for(uint8_t i = 0; i < 4; i++)
    {
        if(i != 0)
        {
            print(".", 1);
        }
        print(ip.octets[i]);
    }
    return !overflow;
}

// ---- server -------------------------------------------------------------------

void HttpServer::begin(uint16_t port)
{
    stop();
    tcp.begin(TcpServer::Config{
        port,
        maxConnections,
        requestTimeoutMs,       // idle connections may be closed for a new client
        0,
    });
}

void HttpServer::stop(void)
{
    for(uint8_t i = 0; i < maxConnections; i++)
    {
        abortUpload(i);
    }
    tcp.stop();
    for(Slot & s : slots)
    {
        s = Slot{};
    }
}

bool HttpServer::idle(void) const
{
    for(const Slot & s : slots)
    {
        if(s.phase != Phase::Free)
        {
            return false;
        }
    }
    return true;
}

HttpServer::Slot * HttpServer::slotFor(const TcpServer::Connection & c)
{
    Slot * free = nullptr;
    for(Slot & s : slots)
    {
        if(s.phase != Phase::Free && s.conn == c)
        {
            return &s;
        }
        if(s.phase == Phase::Free && free == nullptr)
        {
            free = &s;
        }
    }
    if(free != nullptr)
    {
        *free = Slot{};
        free->conn = c;
        free->phase = Phase::Receiving;
        free->since = net.millis();
        tcp.setBusy(c, true);   // a client that half-closes after its request still gets the answer
    }
    return free;
}

void HttpServer::poll(void)
{
    tcp.poll();

    // New data: requests are collected, data after a request is ignored.
    for(uint8_t k = 0; k < maxConnections; k++)
    {
        const TcpServer::Connection c = tcp.nextReadable();
        if(!c.valid())
        {
            break;
        }
        Slot * s = slotFor(c);
        if(s == nullptr)
        {
            tcp.read(c, nullptr, 0xFFFF);
            tcp.close(c);
            continue;
        }
        const uint8_t i = static_cast<uint8_t>(s - slots);
        if(s->phase == Phase::Receiving)
        {
            receive(i);
        }
        else if(s->phase == Phase::Uploading)
        {
            receiveUpload(i);
        }
        else
        {
            tcp.read(c, nullptr, 0xFFFF);
        }
    }

    const uint32_t now = net.millis();
    for(uint8_t i = 0; i < maxConnections; i++)
    {
        Slot & s = slots[i];
        if(s.phase == Phase::Free)
        {
            continue;
        }
        if(!tcp.isConnected(s.conn))
        {
            abortUpload(i);
            release(i);                         // client has gone
            continue;
        }
        switch(s.phase)
        {
            case Phase::Receiving:
                if(now - s.since > requestTimeoutMs)
                {
                    respondError(i, 408);
                }
                break;
            case Phase::Uploading:
                if(now - s.since > requestTimeoutMs)
                {
                    abortUpload(i);
                    respondError(i, 408);
                }
                break;
            case Phase::SendingHeader:
            case Phase::SendingBody:
                pump(i);
                break;
            case Phase::Closing:
                if(tcp.sendComplete(s.conn))
                {
                    tcp.close(s.conn);
                    release(i);
                }
                break;
            case Phase::Free:
                break;
        }
    }
}

void HttpServer::receive(uint8_t i)
{
    Slot & s = slots[i];
    char * buf = buffers.request[i];
    const uint16_t space = static_cast<uint16_t>(requestSize - s.received);
    if(space == 0)
    {
        respondError(i, 413);
        return;
    }
    s.received = static_cast<uint16_t>(s.received + tcp.read(s.conn, reinterpret_cast<uint8_t *>(&buf[s.received]), space));
    buf[s.received] = '\0';
    if(!parse(i) && s.received == requestSize)
    {
        respondError(i, 413);                   // headers or body do not fit
    }
}

bool HttpServer::parse(uint8_t i)
{
    Slot & s = slots[i];
    char * buf = buffers.request[i];
    const char * end = buf + s.received;

    // End of the headers
    const char * headerEnd = nullptr;
    for(const char * p = buf; p + 3 < end; p++)
    {
        if(p[0] == '\r' && p[1] == '\n' && p[2] == '\r' && p[3] == '\n')
        {
            headerEnd = p;
            break;
        }
    }
    if(headerEnd == nullptr)
    {
        return false;
    }

    // Content-Length
    uint32_t contentLength = 0;
    for(const char * line = buf; line < headerEnd; )
    {
        const char * eol = line;
        while(eol < headerEnd && *eol != '\r')
        {
            eol++;
        }
        if(startsWithNoCase(line, eol, "content-length:"))
        {
            for(const char * p = line + 15; p < eol; p++)
            {
                if(*p >= '0' && *p <= '9')
                {
                    contentLength = contentLength * 10 + static_cast<uint32_t>(*p - '0');
                    if(contentLength > maxContentLength)
                    {
                        contentLength = maxContentLength;
                        break;
                    }
                }
            }
        }
        line = eol + 2;
    }

    const char * body = headerEnd + 4;

    // Request line: METHOD SP PATH[?QUERY] SP VERSION
    HttpRequest req;
    const char * p = buf;
    const char * sp = static_cast<const char *>(std::memchr(p, ' ', headerEnd - p));
    if(sp == nullptr)
    {
        respondError(i, 400);
        return true;
    }
    const size_t methodLength = static_cast<size_t>(sp - p);
    req.method = (methodLength == 3 && std::memcmp(p, "GET", 3) == 0)  ? HttpRequest::Method::Get
               : (methodLength == 4 && std::memcmp(p, "POST", 4) == 0) ? HttpRequest::Method::Post
               : HttpRequest::Method::Other;
    req.path = sp + 1;
    const char * pathEnd = req.path;
    while(pathEnd < headerEnd && *pathEnd != ' ' && *pathEnd != '?' && *pathEnd != '\r')
    {
        pathEnd++;
    }
    req.pathLength = static_cast<uint16_t>(pathEnd - req.path);
    if(pathEnd < headerEnd && *pathEnd == '?')
    {
        req.query = pathEnd + 1;
        const char * queryEnd = req.query;
        while(queryEnd < headerEnd && *queryEnd != ' ' && *queryEnd != '\r')
        {
            queryEnd++;
        }
        req.queryLength = static_cast<uint16_t>(queryEnd - req.query);
    }

    if(req.method == HttpRequest::Method::Post && handler.isUpload(req))
    {
        startUpload(i, req, contentLength, body, end);
        return true;
    }

    if(body + contentLength > buf + requestSize)
    {
        respondError(i, 413);
        return true;
    }
    if(body + contentLength > end)
    {
        return false;                           // body not complete yet
    }
    req.body = body;
    req.bodyLength = static_cast<uint16_t>(contentLength);
    buf[(body - buf) + contentLength] = '\0';

    respond(i, req);
    return true;
}

void HttpServer::startUpload(uint8_t i, const HttpRequest & request, uint32_t contentLength, const char * body, const char * end)
{
    Slot & s = slots[i];
    s.bodyOffset = static_cast<uint16_t>(body - buffers.request[i]);
    if(requestSize - s.bodyOffset < minUploadBuffer)
    {
        respondError(i, 413);                   // headers too long, no room for the body parts
        return;
    }
    s.request = request;
    s.uploadLeft = contentLength;
    if(!handler.uploadBegin(request, contentLength))
    {
        respond(i, s.request);
        return;
    }
    s.uploadOk = true;
    s.phase = Phase::Uploading;

    // The first part came with the headers (anything behind the body is ignored).
    const uint32_t already = static_cast<uint32_t>(end - body);
    uploadPart(i, reinterpret_cast<const uint8_t *>(body), static_cast<uint16_t>(already < contentLength ? already : contentLength));
}

void HttpServer::receiveUpload(uint8_t i)
{
    Slot & s = slots[i];
    uint8_t * part = reinterpret_cast<uint8_t *>(&buffers.request[i][s.bodyOffset]);
    const uint16_t space = static_cast<uint16_t>(requestSize - s.bodyOffset);
    const uint16_t want = s.uploadLeft < space ? static_cast<uint16_t>(s.uploadLeft) : space;
    const uint16_t n = tcp.read(s.conn, part, want);
    if(n > 0)
    {
        s.since = net.millis();                 // the timeout applies to pauses
        uploadPart(i, part, n);
    }
}

void HttpServer::uploadPart(uint8_t i, const uint8_t * data, uint16_t length)
{
    Slot & s = slots[i];
    s.uploadLeft -= length;
    if(s.uploadOk && length > 0)
    {
        s.uploadOk = handler.uploadData(data, length);
    }
    if(s.uploadLeft == 0)
    {
        respond(i, s.request);                  // the handler knows the result
    }
}

void HttpServer::abortUpload(uint8_t i)
{
    if(slots[i].phase == Phase::Uploading)
    {
        slots[i].phase = Phase::Receiving;      // no second abort
        handler.uploadAbort();
    }
}

void HttpServer::respond(uint8_t i, const HttpRequest & request)
{
    HttpResponse response;
    response.buffer = buffers.body[i];
    response.capacity = bodySize;
    handler.handle(request, response);
    if(response.overflow)
    {
        respondError(i, 500);
        return;
    }
    finishResponse(i, response);
}

void HttpServer::respondError(uint8_t i, uint16_t status)
{
    HttpResponse response;
    response.buffer = buffers.body[i];
    response.capacity = bodySize;
    response.setStatus(status);
    response.print(statusText(status));
    finishResponse(i, response);
}

void HttpServer::finishResponse(uint8_t i, HttpResponse & response)
{
    Slot & s = slots[i];
    if(response.constBody != nullptr)
    {
        s.body = response.constBody;
        s.bodyLength = response.constLength;
    }
    else
    {
        s.body = reinterpret_cast<const uint8_t *>(buffers.body[i]);
        s.bodyLength = response.length;
    }

    Writer h{buffers.header[i], headerSize};
    h.put("HTTP/1.1 ");
    h.put(response.status);
    h.put(" ");
    h.put(statusText(response.status));
    h.put("\r\nContent-Type: ");
    h.put(response.contentType);
    h.put("\r\nContent-Length: ");
    h.put(s.bodyLength);
    if(response.gzip)
    {
        h.put("\r\nContent-Encoding: gzip");
    }
    h.put("\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n");
    s.headerLength = h.len;     // headerSize is chosen to fit all of the above

    s.sent = 0;
    s.phase = Phase::SendingHeader;
    pump(i);
}

void HttpServer::pump(uint8_t i)
{
    Slot & s = slots[i];
    if(s.phase == Phase::SendingHeader)
    {
        if(!tcp.write(s.conn, reinterpret_cast<const uint8_t *>(buffers.header[i]), s.headerLength))
        {
            return;                             // no room yet, next poll()
        }
        s.phase = Phase::SendingBody;
    }
    while(s.phase == Phase::SendingBody)
    {
        const uint16_t left = static_cast<uint16_t>(s.bodyLength - s.sent);
        if(left == 0)
        {
            s.phase = Phase::Closing;
            break;
        }
        const uint16_t n = left < chunkSize ? left : chunkSize;
        if(!tcp.write(s.conn, s.body + s.sent, n))
        {
            break;                              // TX buffer full, next poll()
        }
        s.sent = static_cast<uint16_t>(s.sent + n);
    }
}

void HttpServer::release(uint8_t i)
{
    tcp.setBusy(slots[i].conn, false);
    slots[i] = Slot{};
}

} // namespace Net
