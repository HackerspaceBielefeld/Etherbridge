/**
* @file     TcpServer.cpp
* @brief    TCP server, see TcpServer.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Net/TcpServer.hpp"

namespace Net
{

using Status = W5500::Status;
using Command = W5500::Command;
using Irq = W5500::SocketIrq;

uint8_t TcpServer::slotCount(void) const
{
    return config.maxConnections < maxSlots ? config.maxConnections : maxSlots;
}

void TcpServer::begin(const Config & cfg)
{
    stop();
    config = cfg;
    running = true;
    lastScan = net.millis() - scanIntervalMs;      // scan (and listen) at the next poll()
}

void TcpServer::stop(void)
{
    for(Slot & sl : slots)
    {
        if(sl.socket != Interface::noSocket)
        {
            net.releaseSocket(sl.socket);
        }
        sl = Slot{};
    }
    running = false;
}

void TcpServer::poll(void)
{
    if(!running)
    {
        return;
    }
    const uint32_t now = net.millis();
    const uint8_t n = slotCount();

    // Events collected by the Interface (INTn): cheap, no SPI access.
    bool anyEvent = false;
    for(uint8_t i = 0; i < n; i++)
    {
        Slot & sl = slots[i];
        if(sl.socket == Interface::noSocket)
        {
            continue;
        }
        const uint8_t ev = net.takeEvents(sl.socket);
        if(ev == 0)
        {
            continue;
        }
        anyEvent = true;
        if(ev & Irq::SendOk)
        {
            sl.sending = false;
            if(sl.sendQueued && net.device().command(sl.socket, Command::Send))
            {
                sl.sending = true;              // data written while the last SEND was running
            }
            sl.sendQueued = false;
            sl.queuedLength = 0;
        }
        if(ev & Irq::Timeout)                   // connection lost, the chip closes the socket
        {
            sl.sending = false;
            sl.sendQueued = false;
            sl.queuedLength = 0;
        }
        if(ev & Irq::Recv)
        {
            sl.rxPending = true;
            sl.lastActivity = now;
        }
    }

    // Status scan only after an event or every scanIntervalMs (timeouts).
    if(!anyEvent && now - lastScan < scanIntervalMs)
    {
        return;
    }
    lastScan = now;

    bool listening = false;
    Slot * oldestIdle = nullptr;
    Slot * freeSlot = nullptr;
    for(uint8_t i = 0; i < n; i++)
    {
        Slot & sl = slots[i];
        if(sl.socket != Interface::noSocket)
        {
            scan(sl, now, listening, oldestIdle);
        }
        if(sl.socket == Interface::noSocket && freeSlot == nullptr)
        {
            freeSlot = &sl;
        }
    }

    // Keep one socket listening. Without a free slot, make room by closing
    // the connection that has been idle for the longest time.
    if(!listening)
    {
        if(freeSlot != nullptr)
        {
            openListener(*freeSlot);
        }
        else if(oldestIdle != nullptr)
        {
            startClose(*oldestIdle, now);
        }
    }
}

void TcpServer::scan(Slot & sl, uint32_t now, bool & listening, Slot * & oldestIdle)
{
    const W5500 & chip = net.device();
    const Status st = chip.status(sl.socket);

    switch(st)
    {
        case Status::Listen:
        case Status::SynRecv:
            listening = true;
            break;

        case Status::Init:                          // opened, LISTEN not (yet) accepted
            if(chip.command(sl.socket, Command::Listen))
            {
                listening = true;
            }
            break;

        case Status::Established:
        case Status::CloseWait:
        {
            if(!sl.connected)                       // a new client on this socket
            {
                sl.connected = true;
                sl.generation = ++generationCounter;
                sl.busy = false;
                sl.sending = false;
                sl.closing = false;
                sl.rxPending = true;                // data may have arrived with the connection
                sl.lastActivity = now;
            }
            if(sl.closing)
            {
                if(now - sl.lastActivity > closeTimeoutMs)
                {
                    chip.command(sl.socket, Command::Close);
                }
                break;
            }
            if(st == Status::CloseWait)
            {
                // The peer has closed its side. Close ours once all received
                // data is read and no request of this client is pending.
                if(sl.rxPending && chip.rxReceived(sl.socket) == 0)
                {
                    sl.rxPending = false;
                }
                if(!sl.busy && !sl.rxPending && !sl.sending && !sl.sendQueued)
                {
                    startClose(sl, now);
                }
                break;
            }
            const uint32_t idle = now - sl.lastActivity;
            if(config.idleTimeoutMs != 0 && !sl.busy && idle > config.idleTimeoutMs
               && (oldestIdle == nullptr || idle > now - oldestIdle->lastActivity))
            {
                oldestIdle = &sl;
            }
            break;
        }

        case Status::FinWait:
        case Status::Closing:
        case Status::TimeWait:
        case Status::LastAck:
            if(!sl.closing)                         // closed by the peer or the chip
            {
                sl.closing = true;
                sl.lastActivity = now;
            }
            if(now - sl.lastActivity > closeTimeoutMs)
            {
                chip.command(sl.socket, Command::Close);
            }
            break;

        case Status::Closed:
        default:
            net.releaseSocket(sl.socket);
            sl = Slot{};
            break;
    }
}

void TcpServer::openListener(Slot & sl)
{
    const uint8_t s = net.allocateSocket();
    if(s == Interface::noSocket)
    {
        return;
    }
    const W5500 & chip = net.device();
    if(!chip.openSocket(s, W5500::Protocol::Tcp, W5500::ModeFlag::NoDelayedAck, config.port))
    {
        net.releaseSocket(s);
        return;
    }
    chip.setKeepAlive(s, config.keepAlive5s);
    if(!chip.command(s, Command::Listen))
    {
        net.releaseSocket(s);
        return;
    }
    sl = Slot{};
    sl.socket = s;
    sl.lastActivity = net.millis();
}

void TcpServer::startClose(Slot & sl, uint32_t now)
{
    net.device().command(sl.socket, Command::Discon);
    sl.closing = true;
    sl.busy = false;
    sl.lastActivity = now;
}

// ---- connections ------------------------------------------------------------------

TcpServer::Slot * TcpServer::slotOf(const Connection & c)
{
    if(!c.valid())
    {
        return nullptr;
    }
    for(uint8_t i = 0; i < slotCount(); i++)
    {
        Slot & sl = slots[i];
        if(sl.socket == c.socket && sl.generation == c.generation && sl.connected)
        {
            return &sl;
        }
    }
    return nullptr;
}

const TcpServer::Slot * TcpServer::slotOf(const Connection & c) const
{
    return const_cast<TcpServer *>(this)->slotOf(c);
}

TcpServer::Connection TcpServer::nextReadable(void)
{
    const uint8_t n = slotCount();
    for(uint8_t k = 0; k < n; k++)
    {
        const uint8_t i = static_cast<uint8_t>((nextRead + k) % n);
        Slot & sl = slots[i];
        if(sl.socket == Interface::noSocket || !sl.connected || sl.closing || !sl.rxPending)
        {
            continue;
        }
        if(net.device().rxReceived(sl.socket) > 0)
        {
            nextRead = static_cast<uint8_t>((i + 1) % n);
            return Connection{sl.socket, sl.generation};
        }
        sl.rxPending = false;
    }
    return Connection{};
}

bool TcpServer::isConnected(const Connection & c) const
{
    const Slot * sl = slotOf(c);
    return sl != nullptr && !sl->closing;
}

uint16_t TcpServer::available(const Connection & c) const
{
    const Slot * sl = slotOf(c);
    return (sl != nullptr) ? net.device().rxReceived(sl->socket) : 0;
}

uint16_t TcpServer::peek(const Connection & c, uint8_t * buf, uint16_t len) const
{
    const Slot * sl = slotOf(c);
    if(sl == nullptr || buf == nullptr)
    {
        return 0;
    }
    const W5500 & chip = net.device();
    const uint16_t received = chip.rxReceived(sl->socket);
    const uint16_t n = (len < received) ? len : received;
    if(n > 0)
    {
        // Sn_RX_RD reads back correctly here: read() always issues RECV
        // right after moving it (see W5500.hpp).
        chip.readRxAt(sl->socket, chip.rxReadPointer(sl->socket), buf, n);
    }
    return n;
}

uint16_t TcpServer::read(const Connection & c, uint8_t * buf, uint16_t len)
{
    Slot * sl = slotOf(c);
    if(sl == nullptr)
    {
        return 0;
    }
    const W5500 & chip = net.device();
    const uint16_t received = chip.rxReceived(sl->socket);
    const uint16_t n = (len < received) ? len : received;
    if(n > 0)
    {
        chip.readRx(sl->socket, buf, n);
        chip.command(sl->socket, Command::Recv);
        sl->lastActivity = net.millis();
    }
    if(n == received)
    {
        sl->rxPending = false;          // a new RECV event sets it again
    }
    return n;
}

bool TcpServer::write(const Connection & c, const uint8_t * data, uint16_t len)
{
    Slot * sl = slotOf(c);
    if(sl == nullptr || sl->closing)
    {
        return false;
    }
    if(len == 0)
    {
        return true;
    }
    const W5500 & chip = net.device();
    const uint16_t free = chip.txFree(sl->socket);
    if(free < sl->queuedLength || free - sl->queuedLength < len)
    {
        return false;
    }
    sl->lastActivity = net.millis();
    if(sl->sending)
    {
        // No SEND before SEND_OK of the previous one: append to the TX buffer
        // and send it from poll(). Sn_TX_WR reads back the value of the last
        // SEND, so the end of the queued data is kept here.
        const uint16_t start = sl->sendQueued ? sl->queuedEnd : chip.txWritePointer(sl->socket);
        chip.writeTxAt(sl->socket, start, data, len);
        sl->queuedEnd = static_cast<uint16_t>(start + len);
        sl->queuedLength += len;
        chip.setTxWritePointer(sl->socket, sl->queuedEnd);
        sl->sendQueued = true;
        return true;
    }
    chip.writeTx(sl->socket, data, len);
    if(!chip.command(sl->socket, Command::Send))
    {
        return false;
    }
    sl->sending = true;
    return true;
}

bool TcpServer::sendComplete(const Connection & c) const
{
    const Slot * sl = slotOf(c);
    return sl == nullptr || (!sl->sending && !sl->sendQueued);
}

void TcpServer::close(const Connection & c)
{
    Slot * sl = slotOf(c);
    if(sl != nullptr && !sl->closing)
    {
        startClose(*sl, net.millis());
    }
}

Ip4 TcpServer::remoteIp(const Connection & c) const
{
    const Slot * sl = slotOf(c);
    return (sl != nullptr) ? net.device().destinationIp(sl->socket) : Ip4{};
}

uint16_t TcpServer::remotePort(const Connection & c) const
{
    const Slot * sl = slotOf(c);
    return (sl != nullptr) ? net.device().destinationPort(sl->socket) : 0;
}

void TcpServer::setBusy(const Connection & c, bool busy)
{
    Slot * sl = slotOf(c);
    if(sl != nullptr)
    {
        sl->busy = busy;
        if(!busy)
        {
            sl->lastActivity = net.millis();
        }
    }
}

} // namespace Net
