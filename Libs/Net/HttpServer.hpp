/**
* @file     HttpServer.hpp
* @brief    Minimal HTTP/1.1 server on a TcpServer: one request per
*           connection (Connection: close), request line, Content-Length and
*           body; responses from constant memory (e.g. an embedded page in
*           flash) or printed into a buffer. Nothing blocks: requests are
*           collected and responses sent in chunks across poll() calls.
*
*           The application implements HttpHandler and decides what to answer.
*           Bodies larger than the request buffer (file uploads) can be passed
*           to the handler in parts as they arrive, see HttpHandler::isUpload().
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.1 - Uploads (body streamed to the handler), query string.
*           1.0 - Initial version.
*/
#ifndef NET_HTTPSERVER_HPP_
#define NET_HTTPSERVER_HPP_

#include <cstddef>
#include <cstdint>
#include "Net/Address.hpp"
#include "Net/Interface.hpp"
#include "Net/TcpServer.hpp"

namespace Net
{

struct HttpRequest
{
    enum class Method : uint8_t { Get, Post, Other };

    Method method = Method::Other;
    const char * path = nullptr;     // without query string, not terminated
    uint16_t pathLength = 0;
    const char * query = nullptr;    // after '?', not terminated
    uint16_t queryLength = 0;
    const char * body = nullptr;     // terminated with '\0' (not part of bodyLength); nullptr for uploads
    uint16_t bodyLength = 0;

    /// Compares the path, e.g. pathIs("/api/config").
    bool pathIs(const char * p) const;

    /// Value of a query parameter (name=value, separated by '&'), not decoded.
    bool queryParam(const char * name, const char *& value, uint16_t & length) const;
};

class HttpResponse
{
public:
    void setStatus(uint16_t code) { status = code; }
    void setContentType(const char * type) { contentType = type; }

    /// Body from constant memory, not copied (must stay valid while sending).
    void setBody(const uint8_t * data, uint16_t length, bool gzipEncoded = false);

    /// Appends to the body in the response buffer. Returns false when the
    /// buffer is full; the response then becomes 500.
    bool print(const char * text);
    bool print(const char * text, size_t length);
    bool print(uint32_t value);
    bool print(const Ip4 & ip);       // dotted decimal

private:
    friend class HttpServer;

    uint16_t status = 200;
    const char * contentType = "text/plain";
    const uint8_t * constBody = nullptr;
    uint16_t constLength = 0;
    bool gzip = false;
    char * buffer = nullptr;
    uint16_t capacity = 0;
    uint16_t length = 0;
    bool overflow = false;
};

class HttpHandler
{
public:
    /// Answers a request. For an upload it is called after the last part of
    /// the body, or at once if uploadBegin() refused it.
    virtual void handle(const HttpRequest & request, HttpResponse & response) = 0;

    /// true: the body of this POST request is passed to uploadData() in parts
    /// as it arrives instead of being collected (no size limit). Called once
    /// the headers are complete.
    virtual bool isUpload(const HttpRequest & request) { (void)request; return false; }

    /// Start of an upload with contentLength bytes. false refuses it: handle()
    /// answers at once and the rest of the body is discarded.
    virtual bool uploadBegin(const HttpRequest & request, uint32_t contentLength) { (void)request; (void)contentLength; return false; }

    /// Next part of the body. false: the rest is received but discarded, then
    /// handle() answers.
    virtual bool uploadData(const uint8_t * data, uint16_t length) { (void)data; (void)length; return false; }

    /// Upload cancelled (connection lost, timeout), handle() is not called.
    virtual void uploadAbort(void) {}

protected:
    constexpr HttpHandler() = default;
    ~HttpHandler() = default;
};

class HttpServer
{
public:
    static constexpr uint8_t maxConnections = 2;
    static constexpr uint16_t requestSize = 2048;      // request line, headers and body (CAN filter list: about 900 bytes)
    static constexpr uint16_t headerSize = 192;        // response status line and headers
    static constexpr uint16_t bodySize = 1024;         // printed response body
    static constexpr uint32_t requestTimeoutMs = 5000;    // also: longest pause during an upload

    /// Per-connection buffers, kept apart from the server object so that a
    /// zero-initialised instance goes to .bss.
    struct Buffers
    {
        char request[maxConnections][requestSize + 1];
        char header[maxConnections][headerSize];
        char body[maxConnections][bodySize];
    };

    constexpr HttpServer(Interface & net, HttpHandler & handler, Buffers & buffers)
    : net(net), tcp(net), handler(handler), buffers(buffers)
    {}

    void begin(uint16_t port);
    void stop(void);

    /// Call from the main loop.
    void poll(void);

    /// true if no request is being received or answered.
    bool idle(void) const;

private:
    enum class Phase : uint8_t { Free, Receiving, Uploading, SendingHeader, SendingBody, Closing };

    struct Slot
    {
        TcpServer::Connection conn{};
        Phase phase = Phase::Free;
        uint32_t since = 0;
        uint16_t received = 0;
        uint16_t headerLength = 0;
        const uint8_t * body = nullptr;
        uint16_t bodyLength = 0;
        uint16_t sent = 0;
        // upload: request line and headers stay in the request buffer, the
        // body parts are read behind them
        HttpRequest request{};
        uint32_t uploadLeft = 0;
        uint16_t bodyOffset = 0;
        bool uploadOk = false;
    };

    Slot * slotFor(const TcpServer::Connection & c);
    void receive(uint8_t i);
    bool parse(uint8_t i);
    void startUpload(uint8_t i, const HttpRequest & request, uint32_t contentLength, const char * body, const char * end);
    void receiveUpload(uint8_t i);
    void uploadPart(uint8_t i, const uint8_t * data, uint16_t length);
    void respond(uint8_t i, const HttpRequest & request);
    void respondError(uint8_t i, uint16_t status);
    void finishResponse(uint8_t i, HttpResponse & response);
    void pump(uint8_t i);
    void release(uint8_t i);
    void abortUpload(uint8_t i);

    Interface & net;
    TcpServer tcp;
    HttpHandler & handler;
    Buffers & buffers;
    Slot slots[maxConnections] = {};
};

} // namespace Net

#endif /* NET_HTTPSERVER_HPP_ */
