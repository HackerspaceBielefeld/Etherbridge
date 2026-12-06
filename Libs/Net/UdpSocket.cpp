/**
* @file     UdpSocket.cpp
* @brief    UDP socket, see UdpSocket.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Net/UdpSocket.hpp"

namespace Net
{

using Irq = W5500::SocketIrq;

bool UdpSocket::open(uint16_t localPort, uint8_t modeFlags)
{
    close();

    const uint8_t s = net.allocateSocket();
    if(s == Interface::noSocket)
    {
        return false;
    }
    if(!net.device().openSocket(s, W5500::Protocol::Udp, modeFlags, localPort))
    {
        net.releaseSocket(s);
        return false;
    }
    socket = s;
    rxRemaining = 0;
    rxStarted = false;
    inPacket = false;
    sending = false;
    return true;
}

void UdpSocket::close(void)
{
    if(isOpen())
    {
        net.releaseSocket(socket);
        socket = Interface::noSocket;
    }
    rxRemaining = 0;
    rxStarted = false;
    inPacket = false;
    sending = false;
}

// ---- receive ----------------------------------------------------------------

bool UdpSocket::receive(Datagram & dg)
{
    if(!isOpen())
    {
        return false;
    }
    discard();

    const W5500 & chip = net.device();
    const uint16_t received = chip.rxReceived(socket);
    if(received < W5500::udpHeaderSize)
    {
        return false;
    }

    uint8_t h[W5500::udpHeaderSize];
    chip.readRx(socket, h, sizeof(h));
    rxStarted = true;

    dg.remoteIp = Ip4(h[0], h[1], h[2], h[3]);
    dg.remotePort = static_cast<uint16_t>((h[4] << 8) | h[5]);
    dg.length = static_cast<uint16_t>((h[6] << 8) | h[7]);

    if(dg.length > received - W5500::udpHeaderSize)
    {
        // Inconsistent header: drop everything that is in the buffer.
        chip.readRx(socket, nullptr, received - W5500::udpHeaderSize);
        discard();
        return false;
    }
    rxRemaining = dg.length;
    return true;
}

uint16_t UdpSocket::read(uint8_t * buf, uint16_t len)
{
    if(!isOpen())
    {
        return 0;
    }
    const uint16_t n = (len < rxRemaining) ? len : rxRemaining;
    if(n > 0)
    {
        net.device().readRx(socket, buf, n);
        rxRemaining -= n;
    }
    return n;
}

void UdpSocket::discard(void)
{
    if(!isOpen() || !rxStarted)
    {
        return;
    }
    const W5500 & chip = net.device();
    if(rxRemaining > 0)
    {
        chip.readRx(socket, nullptr, rxRemaining);
        rxRemaining = 0;
    }
    chip.command(socket, W5500::Command::Recv);
    rxStarted = false;
}

// ---- send -----------------------------------------------------------------------

void UdpSocket::updateSendState(void)
{
    const uint8_t ev = net.takeEvents(socket);
    if(ev & Irq::SendOk)
    {
        sending = false;
    }
    if(ev & Irq::Timeout)       // ARP failed, the datagram was not sent
    {
        sending = false;
        timeouts++;
    }
}

bool UdpSocket::canSend(void)
{
    if(!isOpen())
    {
        return false;
    }
    updateSendState();
    return !sending && !inPacket;
}

bool UdpSocket::beginPacket(const Ip4 & ip, uint16_t port)
{
    if(!canSend())
    {
        return false;
    }
    const W5500 & chip = net.device();
    chip.setDestination(socket, ip, port);
    txStart = chip.txWritePointer(socket);
    txSpace = chip.txFree(socket);
    txLength = 0;
    txOverflow = false;
    inPacket = true;
    return true;
}

bool UdpSocket::write(const uint8_t * data, uint16_t len)
{
    if(!inPacket || txOverflow)
    {
        return false;
    }
    if(len > txSpace - txLength)
    {
        txOverflow = true;
        return false;
    }
    net.device().writeTx(socket, data, len);
    txLength += len;
    return true;
}

bool UdpSocket::endPacket(void)
{
    if(!inPacket)
    {
        return false;
    }
    inPacket = false;

    const W5500 & chip = net.device();
    if(txOverflow || txLength == 0)
    {
        chip.setTxWritePointer(socket, txStart);      // drop what was written
        return false;
    }
    if(!chip.command(socket, W5500::Command::Send))
    {
        return false;
    }
    sending = true;
    return true;
}

} // namespace Net
