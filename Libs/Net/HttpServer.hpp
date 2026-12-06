/**
* @file     HttpServer.hpp
* @brief    Minimal HTTP/1.1 server on a TcpServer: one request per
*           connection (Connection: close), request line, Content-Length and
*           body; responses from constant memory (e.g. an embedded page in
*           flash) or printed into a buffer. Nothing blocks: requests are
*           collected and responses sent in chunks across poll() calls.
*
*           The application implements HttpHandler and decides what to answer.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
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
    const char * body = nullptr;     // terminated with '\0' (not part of bodyLength)
    uint16_t bodyLength = 0;

    /// Compares the path, e.g. pathIs("/api/config").
    bool pathIs(const char * p) const;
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
    virtual void handle(const HttpRequest & request, HttpResponse & response) = 0;

protected:
    constexpr HttpHandler() = default;
    ~HttpHandler() = default;
};

class HttpServer
{
public:
    static constexpr uint8_t maxConnections = 2;
    static constexpr uint16_t requestSize = 1536;      // request line, headers and body
    static constexpr uint16_t headerSize = 192;        // response status line and headers
    static constexpr uint16_t bodySize = 1024;         // printed response body
    static constexpr uint32_t requestTimeoutMs = 5000;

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
    enum class Phase : uint8_t { Free, Receiving, SendingHeader, SendingBody, Closing };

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
    };

    Slot * slotFor(const TcpServer::Connection & c);
    void receive(uint8_t i);
    bool parse(uint8_t i);
    void respond(uint8_t i, const HttpRequest & request);
    void respondError(uint8_t i, uint16_t status);
    void finishResponse(uint8_t i, HttpResponse & response);
    void pump(uint8_t i);
    void release(uint8_t i);

    Interface & net;
    TcpServer tcp;
    HttpHandler & handler;
    Buffers & buffers;
    Slot slots[maxConnections] = {};
};

} // namespace Net

#endif /* NET_HTTPSERVER_HPP_ */
