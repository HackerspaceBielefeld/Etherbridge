/**
* @file     RequestFifo.hpp
* @brief    Request queue of one field bus (RS485 now, CAN later): a FIFO of
*           fixed slots, each with the request metadata and the complete
*           frame (unit ID + PDU, no CRC). Replaces the former pair of
*           circular buffers (headers + one shared 254 byte data buffer).
*
*           Slots never move: a reference to front() stays valid until pop().
*           A slot is constructed by push() only, so the object is all zero
*           and lives in .bss (no copy of 2.7 KB of initial values in flash).
*           Main loop only, not interrupt safe.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef REQUESTFIFO_HPP_
#define REQUESTFIFO_HPP_

#include <cstddef>
#include <cstdint>
#include <memory>       // std::construct_at
#include <type_traits>
#include "ProjectSettings.h"
#include "Net/Address.hpp"
#include "Net/TcpServer.hpp"

/// Metadata of a queued request.
struct RequestHeader
{
    uint8_t tid[2];                     ///< MBAP transaction ID (ignored in RTU over TCP/UDP)
    uint8_t msgLen;                     ///< bytes in Request::frame (2..254)
    Net::Ip4 remIP;                     ///< UDP client (the response goes back there)
    uint16_t remPort;                   ///< UDP client port
    uint8_t requestType;                ///< TCP/UDP/broadcast flags, see ModbusTCP.h
    uint8_t atts;                       ///< attempts on the bus so far
    Net::TcpServer::Connection conn{};  ///< TCP client (stale handles are detected)
};

struct Request
{
    RequestHeader header;
    uint8_t frame[MODBUS_SIZE - 2];     ///< unit ID + PDU, the bus driver appends its checksum
};

template<size_t N>
class RequestFifo
{
    static_assert(N > 0 && N <= 255, "RequestFifo: 1..255 slots");

public:
    static constexpr size_t capacity = N;

    constexpr RequestFifo() = default;

    bool empty(void) const { return count == 0; }
    bool full(void) const { return count == N; }
    size_t size(void) const { return count; }

    /// Oldest request. Only while !empty().
    Request & front(void) { return slots[head].request; }
    const Request & front(void) const { return slots[head].request; }

    /// Request i (0 = oldest), i < size().
    const Request & at(size_t i) const { return slots[(head + i) % N].request; }

    /// Appends a slot at the back and returns it for filling; nullptr if full.
    Request * push(void)
    {
        if(full())
        {
            return nullptr;
        }
        Request * r = std::construct_at(&slots[(head + count) % N].request);
        count = static_cast<uint8_t>(count + 1);
        return r;
    }

    /// Removes the oldest request. Only while !empty().
    void pop(void)
    {
        head = static_cast<uint8_t>((head + 1) % N);
        count = static_cast<uint8_t>(count - 1);
    }

private:
    /// Storage of one request; the request exists from push() to pop().
    union Slot
    {
        constexpr Slot() : unused(0) {}
        uint8_t unused;
        Request request;
    };
    static_assert(std::is_trivially_destructible_v<Request>, "RequestFifo: pop() does not destroy");

    Slot slots[N];
    uint8_t head = 0;
    uint8_t count = 0;
};

#endif /* REQUESTFIFO_HPP_ */
