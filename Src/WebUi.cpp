/**
* @file     WebUi.cpp
* @brief    Configuration web page and JSON API, see WebUi.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.2 - CAN gateway settings, filters and counters.
*           1.1 - Firmware update (Ota.hpp).
*           1.0 - Initial version.
*/

#include "WebUi.hpp"

#include <cstring>
#include "Board.hpp"
#include "BoardConfig.hpp"
#include "ConfigStore.hpp"
#include "ModbusTCP.h"
#include "MsTick.hpp"
#include "WebPage.hpp"
#include "main.h"
#include "Net/HttpServer.hpp"
#include "Nvic.hpp"         // Nvic::systemReset()
#include "Flash.hpp"
#include "ImageInfo.hpp"
#include "Ota.hpp"
#include "Can.hpp"
#include "CanGateway.hpp"

namespace
{

// ---- parsing ------------------------------------------------------------------

int hexDigit(char c)
{
    unsigned d = (unsigned char)c - '0';
    if (d <= 9u) return (int)d;

    d = ((unsigned char)c | 0x20u) - 'a';   // 'A'..'F' -> 'a'..'f'
    if (d <= 5u) return (int)d + 10;

    return -1;
}

/**
 * Finds key in an application/x-www-form-urlencoded body and decodes its
 * value into out ('\0'-terminated). false if the key is missing, the value
 * is malformed or does not fit.
 */
bool formValue(const char * body, uint16_t length, const char * key, char * out, size_t outSize)
{
    const size_t keyLength = std::strlen(key);
    const char * end = body + length;
    for(const char * p = body; p < end; )
    {
        const char * amp = static_cast<const char *>(std::memchr(p, '&', static_cast<size_t>(end - p)));
        if(amp == nullptr)
        {
            amp = end;
        }
        const char * eq = static_cast<const char *>(std::memchr(p, '=', static_cast<size_t>(amp - p)));
        if(eq != nullptr && static_cast<size_t>(eq - p) == keyLength && std::memcmp(p, key, keyLength) == 0)
        {
            size_t n = 0;
            for(const char * q = eq + 1; q < amp; q++)
            {
                char c = *q;
                if(c == '+')
                {
                    c = ' ';
                }
                else if(c == '%')
                {
                    if(amp - q < 3 || hexDigit(q[1]) < 0 || hexDigit(q[2]) < 0)
                    {
                        return false;
                    }
                    c = static_cast<char>(hexDigit(q[1]) * 16 + hexDigit(q[2]));
                    q += 2;
                }
                if(n + 1 >= outSize)
                {
                    return false;
                }
                out[n++] = c;
            }
            out[n] = '\0';
            return true;
        }
        p = amp + 1;
    }
    return false;
}

/// Decimal number without sign, 1..maxValue digits only.
bool parseUint(const char * s, uint32_t maxValue, uint32_t & value)
{
    if(*s == '\0')
    {
        return false;
    }
    uint32_t v = 0;
    for(; *s != '\0'; s++)
    {
        if(*s < '0' || *s > '9')
        {
            return false;
        }
        v = v * 10 + static_cast<uint32_t>(*s - '0');
        if(v > maxValue)
        {
            return false;
        }
    }
    value = v;
    return true;
}

/// Dotted decimal "a.b.c.d".
bool parseIp(const char * s, Net::Ip4 & ip)
{
    for(uint8_t i = 0; i < 4; i++)
    {
        uint32_t v = 0;
        uint8_t digits = 0;
        while(*s >= '0' && *s <= '9' && digits < 3)
        {
            v = v * 10 + static_cast<uint32_t>(*s++ - '0');
            digits++;
        }
        if(digits == 0 || v > 255 || (i < 3 && *s++ != '.'))
        {
            return false;
        }
        ip.octets[i] = static_cast<uint8_t>(v);
    }
    return *s == '\0';
}

/// "xx:xx:xx:xx:xx:xx" (':' or '-').
bool parseMac(const char * s, uint8_t mac[6])
{
    for(uint8_t i = 0; i < 6; i++)
    {
        const int hi = hexDigit(s[0]);
        const int lo = hexDigit(s[1]);
        if(hi < 0 || lo < 0)
        {
            return false;
        }
        mac[i] = static_cast<uint8_t>(hi * 16 + lo);
        s += 2;
        if(i < 5 && *s != ':' && *s != '-')
        {
            return false;
        }
        if(i < 5)
        {
            s++;
        }
    }
    return *s == '\0';
}

uint32_t toU32(const Net::Ip4 & ip)
{
    return (static_cast<uint32_t>(ip.octets[0]) << 24) | (ip.octets[1] << 16) | (ip.octets[2] << 8) | ip.octets[3];
}

Net::Ip4 toIp(const uint8_t a[4])
{
    return Net::Ip4(a[0], a[1], a[2], a[3]);
}

// ---- validation -----------------------------------------------------------------

struct FormError
{
    const char * field;
    const char * message;
};

/**
 * Reads and checks all fields of the form into config/mac.
 * Returns nullptr on success, otherwise the first error.
 */
const FormError * readForm(const char * body, uint16_t length, config_t & config, uint8_t mac[6])
{
    static FormError error;
    auto fail = [](const char * field, const char * message)
    {
        error = FormError{field, message};
        return &error;
    };
    char v[24];
    uint32_t n;

    // Network
    if(!formValue(body, length, "dhcp", v, sizeof(v)) || !parseUint(v, 1, n))
        return fail("dhcp", "DHCP: 0 or 1 expected");
    config.enableDhcp = (n == 1);

    Net::Ip4 ip, subnet, gateway, dns;
    if(!formValue(body, length, "ip", v, sizeof(v)) || !parseIp(v, ip))
        return fail("ip", "Invalid IP address");
    if(!formValue(body, length, "subnet", v, sizeof(v)) || !parseIp(v, subnet))
        return fail("subnet", "Invalid subnet mask");
    if(!formValue(body, length, "gateway", v, sizeof(v)) || !parseIp(v, gateway))
        return fail("gateway", "Invalid gateway");
    if(!formValue(body, length, "dns", v, sizeof(v)) || !parseIp(v, dns))
        return fail("dns", "Invalid DNS server");

    const uint32_t ipv = toU32(ip);
    const uint32_t mask = toU32(subnet);
    if(mask == 0 || ((~mask + 1) & ~mask) != 0 || mask > 0xFFFFFFFCu)
        return fail("subnet", "Subnet mask must be contiguous (/1 to /30)");
    if(ip.octets[0] == 0 || ip.octets[0] == 127 || ip.octets[0] >= 224)
        return fail("ip", "Not a valid unicast address");
    if((ipv & ~mask) == 0 || (ipv & ~mask) == ~mask)
        return fail("ip", "Network or broadcast address of the subnet");
    if(!gateway.isZero() && (toU32(gateway) & mask) != (ipv & mask))
        return fail("gateway", "Gateway is not in the subnet (0.0.0.0 = no gateway)");

    if(!formValue(body, length, "mac", v, sizeof(v)) || !parseMac(v, mac))
        return fail("mac", "MAC address in the format xx:xx:xx:xx:xx:xx expected");
    if(mac[0] & 0x01)
        return fail("mac", "Multicast MAC address (odd first byte) not allowed");
    if((mac[0] | mac[1] | mac[2] | mac[3] | mac[4] | mac[5]) == 0)
        return fail("mac", "MAC address 00:00:00:00:00:00 not allowed");

    // Modbus TCP/UDP
    uint32_t tcpPort, udpPort, timeout;
    if(!formValue(body, length, "tcpPort", v, sizeof(v)) || !parseUint(v, 65535, tcpPort) || tcpPort == 0)
        return fail("tcpPort", "TCP port 1 to 65535");
    if(tcpPort == config.webPort)
        return fail("tcpPort", "TCP port is used by the web page");
    if(!formValue(body, length, "udpPort", v, sizeof(v)) || !parseUint(v, 65535, udpPort) || udpPort == 0)
        return fail("udpPort", "UDP port 1 to 65535");
    if(!formValue(body, length, "rtuOverTcp", v, sizeof(v)) || !parseUint(v, 1, n))
        return fail("rtuOverTcp", "RTU over TCP: 0 or 1 expected");
    config.enableRtuOverTcp = (n == 1);
    if(!formValue(body, length, "tcpTimeout", v, sizeof(v)) || !parseUint(v, 3600, timeout) || timeout == 0)
        return fail("tcpTimeout", "Timeout 1 to 3600 s");

    // Modbus RTU
    uint32_t baudrate, parity, stopBits, responseTimeout, attempts, frameDelay;
    if(!formValue(body, length, "baudrate", v, sizeof(v)) || !parseUint(v, 100'000'000, baudrate)
       || !RS485Line::baudrateValid(ModbusConfig::kernelFrequency, baudrate))
        return fail("baudrate", "Baud rate not supported");
    if(!formValue(body, length, "parity", v, sizeof(v)) || !parseUint(v, 2, parity))
        return fail("parity", "Parity: 0 (none), 1 (even) or 2 (odd) expected");
    if(!formValue(body, length, "stopBits", v, sizeof(v)) || !parseUint(v, 2, stopBits) || stopBits == 0)
        return fail("stopBits", "Stop bits: 1 or 2 expected");
    if(!formValue(body, length, "responseTimeout", v, sizeof(v)) || !parseUint(v, 10000, responseTimeout) || responseTimeout < 10)
        return fail("responseTimeout", "Response timeout 10 to 10000 ms");
    if(!formValue(body, length, "attempts", v, sizeof(v)) || !parseUint(v, 10, attempts) || attempts == 0)
        return fail("attempts", "Attempts 1 to 10");
    if(!formValue(body, length, "frameDelay", v, sizeof(v)) || !parseUint(v, 255, frameDelay))
        return fail("frameDelay", "Delay 0 to 255 ms");

    // CAN
    uint32_t canEnable, canListenOnly, canBitrate, canLocalPort, canRemotePort, canFlushTime;
    Net::Ip4 canRemoteIp;
    if(!formValue(body, length, "canEnable", v, sizeof(v)) || !parseUint(v, 1, canEnable))
        return fail("canEnable", "CAN: 0 or 1 expected");
    if(!formValue(body, length, "canListenOnly", v, sizeof(v)) || !parseUint(v, 1, canListenOnly))
        return fail("canListenOnly", "Listen only: 0 or 1 expected");
    if(!formValue(body, length, "canBitrate", v, sizeof(v)) || !parseUint(v, 1'000'000, canBitrate)
       || !Can::bitrateValid(canBitrate))
        return fail("canBitrate", "CAN bit rate not supported");
    if(!formValue(body, length, "canRemoteIp", v, sizeof(v)) || !parseIp(v, canRemoteIp))
        return fail("canRemoteIp", "Invalid IP address");
    if(canEnable == 1 && (canRemoteIp.octets[0] == 0 || canRemoteIp.octets[0] == 127 || canRemoteIp.octets[0] >= 224))
        return fail("canRemoteIp", "Peer address required (unicast)");
    if(!formValue(body, length, "canLocalPort", v, sizeof(v)) || !parseUint(v, 65535, canLocalPort) || canLocalPort == 0)
        return fail("canLocalPort", "UDP port 1 to 65535");
    if(canLocalPort == udpPort)
        return fail("canLocalPort", "UDP port is used by Modbus UDP");
    if(!formValue(body, length, "canRemotePort", v, sizeof(v)) || !parseUint(v, 65535, canRemotePort) || canRemotePort == 0)
        return fail("canRemotePort", "UDP port 1 to 65535");
    if(!formValue(body, length, "canFlushTime", v, sizeof(v)) || !parseUint(v, 100, canFlushTime) || canFlushTime == 0)
        return fail("canFlushTime", "Collect time 1 to 100 ms");

    std::memcpy(config.ip, ip.octets.data(), 4);
    std::memcpy(config.subnet, subnet.octets.data(), 4);
    std::memcpy(config.gateway, gateway.octets.data(), 4);
    std::memcpy(config.dns, dns.octets.data(), 4);
    config.tcpPort = static_cast<uint16_t>(tcpPort);
    config.udpPort = static_cast<uint16_t>(udpPort);
    config.tcpTimeout = static_cast<uint16_t>(timeout);
    config.baudrate = baudrate;
    config.parity = (parity == 1) ? RS485Line::Parity::Even : (parity == 2) ? RS485Line::Parity::Odd : RS485Line::Parity::None;
    config.stopBits = (stopBits == 2) ? RS485Line::StopBits::Two : RS485Line::StopBits::One;
    config.serialTimeout = static_cast<uint16_t>(responseTimeout);
    config.serialAttempts = static_cast<uint8_t>(attempts);
    config.frameDelay = static_cast<uint8_t>(frameDelay);
    config.canEnable = (canEnable == 1);
    config.canListenOnly = (canListenOnly == 1);
    config.canBitrate = canBitrate;
    std::memcpy(config.canRemoteIp, canRemoteIp.octets.data(), 4);
    config.canLocalPort = static_cast<uint16_t>(canLocalPort);
    config.canRemotePort = static_cast<uint16_t>(canRemotePort);
    config.canFlushTime = static_cast<uint8_t>(canFlushTime);
    return nullptr;
}

// ---- JSON -----------------------------------------------------------------------

void jsonIp(Net::HttpResponse & res, const char * key, const Net::Ip4 & ip, bool comma = true)
{
    res.print("\"");
    res.print(key);
    res.print("\":\"");
    res.print(ip);
    res.print(comma ? "\"," : "\"");
}

void jsonUint(Net::HttpResponse & res, const char * key, uint32_t value)
{
    res.print("\"");
    res.print(key);
    res.print("\":");
    res.print(value);
    res.print(",");
}

void jsonBool(Net::HttpResponse & res, const char * key, bool value)
{
    res.print("\"");
    res.print(key);
    res.print(value ? "\":true," : "\":false,");
}

void jsonMac(Net::HttpResponse & res, const uint8_t mac[6])
{
    static const char hex[] = "0123456789abcdef";
    char s[18];
    for(uint8_t i = 0; i < 6; i++)
    {
        s[i * 3] = hex[mac[i] >> 4];
        s[i * 3 + 1] = hex[mac[i] & 0x0F];
        s[i * 3 + 2] = (i < 5) ? ':' : '\0';
    }
    res.print("\"mac\":\"");
    res.print(s);
    res.print("\",");
}

/// "current":{...} - IP settings in use and their source (no trailing comma).
void currentJson(Net::HttpResponse & res)
{
    const Net::IpConfig & now = net.ipConfig();
    const char * source = dhcp.bound() ? "dhcp" : (now.ip.isZero() ? "none" : "static");

    res.print("\"current\":{\"source\":\"");
    res.print(source);
    res.print("\",");
    jsonBool(res, "link", net.linkUp());
    jsonIp(res, "ip", now.ip);
    jsonIp(res, "subnet", now.subnet);
    jsonIp(res, "gateway", now.gateway);
    jsonIp(res, "dns", now.dns, false);
    res.print("}");
}

void configJson(Net::HttpResponse & res)
{
    const config_t & c = data.config;

    res.setContentType("application/json");
    res.print("{");
    jsonBool(res, "dhcp", c.enableDhcp);
    jsonIp(res, "ip", toIp(c.ip));
    jsonIp(res, "subnet", toIp(c.subnet));
    jsonIp(res, "gateway", toIp(c.gateway));
    jsonIp(res, "dns", toIp(c.dns));
    jsonMac(res, data.mac);
    jsonUint(res, "tcpPort", c.tcpPort);
    jsonUint(res, "udpPort", c.udpPort);
    jsonBool(res, "rtuOverTcp", c.enableRtuOverTcp);
    jsonUint(res, "tcpTimeout", c.tcpTimeout);
    jsonUint(res, "webPort", c.webPort);
    jsonUint(res, "baudrate", c.baudrate);
    jsonUint(res, "parity", static_cast<uint32_t>(c.parity));       // 0 none, 1 even, 2 odd
    jsonUint(res, "stopBits", c.stopBits == RS485Line::StopBits::Two ? 2 : 1);
    jsonUint(res, "responseTimeout", c.serialTimeout);
    jsonUint(res, "attempts", c.serialAttempts);
    jsonUint(res, "frameDelay", c.frameDelay);
    jsonBool(res, "canEnable", c.canEnable);
    jsonBool(res, "canListenOnly", c.canListenOnly);
    jsonUint(res, "canBitrate", c.canBitrate);
    jsonIp(res, "canRemoteIp", toIp(c.canRemoteIp));
    jsonUint(res, "canLocalPort", c.canLocalPort);
    jsonUint(res, "canRemotePort", c.canRemotePort);
    jsonUint(res, "canFlushTime", c.canFlushTime);
    jsonUint(res, "dhcpTimeout", DHCP_TIMEOUT / 1000);
    currentJson(res);
    res.print("}");
}

// ---- status ---------------------------------------------------------------------

uint32_t uptimeSeconds = 0;
uint32_t uptimeMark = 0;        // MsTick time of the last counted second
uint32_t countersResetAt = 0;   // uptimeSeconds at the last counter reset (0 = start)

/// Counts full seconds; called every main loop pass, so the 32 bit ms tick
/// never wraps unnoticed (uptime up to 136 years).
void updateUptime()
{
    const uint32_t now = MsTick::millis();
    while(now - uptimeMark >= 1000)
    {
        uptimeMark += 1000;
        uptimeSeconds++;
    }
}

/**
 * "can":{...} - CAN gateway (no trailing comma):
 *   state          stopped, active, warning, passive, busOff
 *   tec, rec       transmit / receive error counter
 *   rx             frames accepted by the filters
 *   rxLost         frames lost (Rx FIFO or ring buffer full, datagram not sent)
 *   tx             frames passed to the controller
 *   txDropped      frames from the network not sent (buffer full, listen only)
 *   busOff         bus-off events
 *   datagramsIn/Out, invalid (malformed datagrams), foreign (other sender),
 *   unsupported    CAN FD / error frames from the peer
 */
void canJson(Net::HttpResponse & res)
{
    static const char * const states[] = {"stopped", "active", "warning", "passive", "busOff"};
    const Can::Stats & c = Can::stats();
    const CanGateway::Stats & g = CanGateway::stats();
    res.print("\"can\":{\"state\":\"");
    res.print(states[static_cast<uint8_t>(Can::state())]);
    res.print("\",");
    jsonUint(res, "tec", Can::txErrorCount());
    jsonUint(res, "rec", Can::rxErrorCount());
    jsonUint(res, "rx", c.rxFrames);
    jsonUint(res, "rxLost", c.rxLost + g.sendLost);
    jsonUint(res, "tx", c.txFrames);
    jsonUint(res, "txDropped", c.txDropped);
    jsonUint(res, "busOff", c.busOff);
    jsonUint(res, "datagramsIn", g.datagramsIn);
    jsonUint(res, "datagramsOut", g.datagramsOut);
    jsonUint(res, "invalid", g.invalid);
    jsonUint(res, "foreign", g.foreign);
    res.print("\"unsupported\":");
    res.print(g.unsupported);
    res.print("}");
}

/**
 * GET /api/status: uptime, current IP settings, the age of the counters
 * (countersAge, s since the start or the last reset) and the Modbus counters
 * (data.errorCnt, see setSlaveStatus() and checkRequest()):
 *   ok              responses forwarded to the client
 *   exception       slave answered with an exception response
 *   noResponse      exception 0x0B sent (no answer after all attempts, or a
 *                   request to a slave known as not responding)
 *   timeout         response timeouts, every attempt
 *   invalidRtu      RTU frames dropped (CRC, character error, not expected)
 *   invalidRequest  TCP/UDP requests dropped (MBAP header, CRC, length)
 *   overload        exception 0x0A sent (request queue full)
 */
void statusJson(Net::HttpResponse & res)
{
    updateUptime();
    res.setContentType("application/json");
    res.print("{");
    jsonUint(res, "uptime", uptimeSeconds);
    jsonUint(res, "countersAge", uptimeSeconds - countersResetAt);
    currentJson(res);
    res.print(",\"counters\":{");
    jsonUint(res, "ok", data.errorCnt[SLAVE_OK]);
    jsonUint(res, "exception", data.errorCnt[SLAVE_ERROR_0X]);
    jsonUint(res, "noResponse", data.errorCnt[SLAVE_ERROR_0B]);
    jsonUint(res, "timeout", data.errorCnt[ERROR_TIMEOUT]);
    jsonUint(res, "invalidRtu", data.errorCnt[ERROR_RTU]);
    jsonUint(res, "invalidRequest", data.errorCnt[ERROR_TCP]);
    res.print("\"overload\":");
    res.print(data.errorCnt[SLAVE_ERROR_0A]);
    res.print("},");
    canJson(res);
    res.print("}");
}

/// POST /api/counters/reset: clears all Modbus counters (not the uptime).
void resetCounters(Net::HttpResponse & res)
{
    updateUptime();
    for(uint32_t & c : data.errorCnt)
    {
        c = 0;
    }
    CanGateway::resetStats();
    countersResetAt = uptimeSeconds;
    res.setContentType("application/json");
    res.print("{\"ok\":true}");
}

// ---- CAN filters -----------------------------------------------------------------

/**
 * Text format of GET/POST /api/can/filters, one item per line ('\n' or "\r\n"):
 *   std=accept|reject      standard frames matching no filter
 *   ext=accept|reject      extended frames matching no filter
 *   remote=accept|reject   remote frames (reject: all, before the filters)
 *   <S|E> <M|R|D> <A|R> <id1> <id2>
 *       S/E standard/extended, M mask (id2 = mask), R range id1..id2,
 *       D two IDs, A accept / R reject, IDs hexadecimal
 * Filters in the order of evaluation (per frame type, first match decides).
 */
void canFiltersText(Net::HttpResponse & res)
{
    static const char hex[] = "0123456789ABCDEF";
    auto printHex = [&](uint32_t v)
    {
        char s[9];
        uint8_t n = 0;
        do
        {
            s[n++] = hex[v & 0x0Fu];
            v >>= 4;
        } while(v != 0);
        char out[9];
        for(uint8_t i = 0; i < n; i++)
        {
            out[i] = s[n - 1 - i];
        }
        res.print(out, n);
    };

    const Can::FilterSet & f = CanGateway::filters();
    res.setContentType("text/plain");
    res.print(f.rejectStd ? "std=reject\n" : "std=accept\n");
    res.print(f.rejectExt ? "ext=reject\n" : "ext=accept\n");
    res.print(f.rejectRemote ? "remote=reject\n" : "remote=accept\n");
    for(uint8_t i = 0; i < f.count; i++)
    {
        const Can::Filter & x = f.filters[i];
        res.print(x.extended ? "E " : "S ");
        res.print(x.type == Can::Filter::Type::Mask ? "M " : x.type == Can::Filter::Type::Range ? "R " : "D ");
        res.print(x.reject ? "R " : "A ");
        printHex(x.id1);
        res.print(" ");
        printHex(x.id2);
        res.print("\n");
    }
}

/// Hexadecimal number up to 8 digits.
bool parseHexId(const char * s, size_t n, uint32_t & value)
{
    if(n == 0 || n > 8)
    {
        return false;
    }
    uint32_t v = 0;
    for(size_t i = 0; i < n; i++)
    {
        const int d = hexDigit(s[i]);
        if(d < 0)
        {
            return false;
        }
        v = (v << 4) | static_cast<uint32_t>(d);
    }
    value = v;
    return true;
}

/// Parses the text format of canFiltersText(). Returns 0 on success,
/// otherwise the number of the faulty line (1 = first).
uint16_t parseCanFilters(const char * body, uint16_t length, Can::FilterSet & set)
{
    set = Can::FilterSet{false, false, false, 0, {}};
    uint16_t lineNo = 0;
    const char * end = body + length;
    for(const char * line = body; line < end; )
    {
        const char * eol = static_cast<const char *>(std::memchr(line, '\n', static_cast<size_t>(end - line)));
        if(eol == nullptr)
        {
            eol = end;
        }
        lineNo++;

        // Split into up to 5 tokens
        const char * tok[5];
        size_t len[5];
        uint8_t n = 0;
        const char * p = line;
        while(p < eol)
        {
            while(p < eol && (*p == ' ' || *p == '\t' || *p == '\r'))
            {
                p++;
            }
            if(p >= eol)
            {
                break;
            }
            if(n == 5)
            {
                return lineNo;              // too many tokens
            }
            tok[n] = p;
            while(p < eol && *p != ' ' && *p != '\t' && *p != '\r')
            {
                p++;
            }
            len[n] = static_cast<size_t>(p - tok[n]);
            n++;
        }
        line = eol + 1;

        auto is = [&](uint8_t i, const char * s) { return len[i] == std::strlen(s) && std::memcmp(tok[i], s, len[i]) == 0; };
        if(n == 0)
        {
            continue;                       // empty line
        }
        if(n == 1)
        {
            if(is(0, "std=accept") || is(0, "std=reject"))
                set.rejectStd = is(0, "std=reject");
            else if(is(0, "ext=accept") || is(0, "ext=reject"))
                set.rejectExt = is(0, "ext=reject");
            else if(is(0, "remote=accept") || is(0, "remote=reject"))
                set.rejectRemote = is(0, "remote=reject");
            else
                return lineNo;
            continue;
        }
        if(n != 5 || set.count >= Can::maxFilters)
        {
            return lineNo;
        }
        Can::Filter & f = set.filters[set.count];
        if(!(is(0, "S") || is(0, "E")) || !(is(1, "M") || is(1, "R") || is(1, "D")) || !(is(2, "A") || is(2, "R"))
           || !parseHexId(tok[3], len[3], f.id1) || !parseHexId(tok[4], len[4], f.id2))
        {
            return lineNo;
        }
        f.extended = is(0, "E");
        f.type = is(1, "M") ? Can::Filter::Type::Mask : is(1, "R") ? Can::Filter::Type::Range : Can::Filter::Type::Dual;
        f.reject = is(2, "R");
        if(!Can::valid(f))
        {
            return lineNo;
        }
        set.count++;
    }
    return 0;
}

void postCanFilters(const Net::HttpRequest & req, Net::HttpResponse & res)
{
    res.setContentType("application/json");
    static Can::FilterSet set;          // 450 bytes, not on the stack
    const uint16_t line = parseCanFilters(req.body, req.bodyLength, set);
    if(line != 0)
    {
        res.setStatus(400);
        res.print("{\"ok\":false,\"line\":");
        res.print(line);
        res.print(",\"error\":\"Invalid filter in line ");
        res.print(line);
        res.print("\"}");
        return;
    }
    if(!Can::valid(set))
    {
        res.setStatus(400);
        res.print("{\"ok\":false,\"line\":0,\"error\":\"At most 28 standard and 8 extended filters\"}");
        return;
    }
    if(!CanGateway::setFilters(set))
    {
        res.setStatus(500);
        res.print("{\"ok\":false,\"line\":0,\"error\":\"EEPROM write failed\"}");
        return;
    }
    res.print("{\"ok\":true}");
}

// ---- firmware -------------------------------------------------------------------

void jsonImage(Net::HttpResponse & res, const ImageInfo & info)
{
    res.print("{\"version\":\"");
    res.print(info.versionMajor);
    res.print(".");
    res.print(info.versionMinor);
    res.print(".");
    res.print(info.versionPatch);
    res.print("\",\"build\":\"");
    res.print(info.build);
    res.print("\"}");
}

/**
 * GET /api/firmware: running image, image in the other bank (null if none),
 * physical bank in use and SWAP_BANK, trial state (remaining s, starts) and
 * the last update event (Ota::text(Event)).
 */
void firmwareJson(Net::HttpResponse & res)
{
    res.setContentType("application/json");
    res.print("{\"running\":");
    jsonImage(res, imageInfo);
    res.print(",\"other\":");
    if(const ImageInfo * other = Ota::otherImage())
    {
        jsonImage(res, *other);
    }
    else
    {
        res.print("null");
    }
    res.print(",");
    jsonUint(res, "bank", Flash::activeBank());
    jsonBool(res, "swapped", Flash::banksSwapped());
    jsonBool(res, "trial", Ota::inTrial());
    jsonUint(res, "trialRemaining", (Ota::trialRemainingMs() + 999) / 1000);
    jsonUint(res, "trialBoots", Ota::trialBoots());
    jsonUint(res, "trialMaxBoots", OTA_TRIAL_BOOTS);
    jsonBool(res, "restartPending", Ota::restartPending());
    jsonUint(res, "maxSize", Flash::bankSize);
    res.print("\"event\":\"");
    res.print(Ota::text(Ota::lastEvent()));
    res.print("\"}");
}

void otaResult(Net::HttpResponse & res, Ota::Result result)
{
    res.setContentType("application/json");
    if(result == Ota::Result::Ok)
    {
        res.print("{\"ok\":true}");
        return;
    }
    res.setStatus(result == Ota::Result::FlashError ? 500 : 400);
    res.print("{\"ok\":false,\"error\":\"");
    res.print(Ota::text(result));
    res.print("\"}");
}

/// 8 hex digits.
bool parseHex32(const char * s, uint16_t length, uint32_t & value)
{
    if(length != 8)
    {
        return false;
    }
    uint32_t v = 0;
    for(uint16_t i = 0; i < length; i++)
    {
        const int d = hexDigit(s[i]);
        if(d < 0)
        {
            return false;
        }
        v = (v << 4) | static_cast<uint32_t>(d);
    }
    value = v;
    return true;
}

// ---- handler --------------------------------------------------------------------

bool restartPending = false;
uint32_t restartRequested = 0;

constexpr uint32_t restartDelayMs = 200;        // after the response has left
constexpr uint32_t restartTimeoutMs = 3000;     // restart even if the client does not close

void postConfig(const Net::HttpRequest & req, Net::HttpResponse & res)
{
    res.setContentType("application/json");

    config_t config = data.config;
    uint8_t mac[6];
    const FormError * err = readForm(req.body, req.bodyLength, config, mac);
    if(err != nullptr)
    {
        res.setStatus(400);
        res.print("{\"ok\":false,\"field\":\"");
        res.print(err->field);
        res.print("\",\"error\":\"");
        res.print(err->message);
        res.print("\"}");
        return;
    }
    if(!ConfigStore::save(config, mac))
    {
        res.setStatus(500);
        res.print("{\"ok\":false,\"field\":\"\",\"error\":\"EEPROM write failed\"}");
        return;
    }
    res.print("{\"ok\":true}");
    restartPending = true;
    restartRequested = net.millis();
}

class WebUi final : public Net::HttpHandler
{
public:
    constexpr WebUi() = default;

    bool isUpload(const Net::HttpRequest & req) override
    {
        return req.pathIs("/api/firmware");
    }

    bool uploadBegin(const Net::HttpRequest & req, uint32_t contentLength) override
    {
        const char * v;
        uint16_t n;
        uint32_t crc;
        if(!req.queryParam("crc", v, n) || !parseHex32(v, n, crc))
        {
            uploadResult = Ota::Result::WrongSize;
            return false;
        }
        uploadResult = Ota::beginUpload(contentLength, crc);
        return uploadResult == Ota::Result::Ok;
    }

    bool uploadData(const uint8_t * data, uint16_t length) override
    {
        uploadResult = Ota::uploadData(data, length);
        return uploadResult == Ota::Result::Ok;
    }

    void uploadAbort(void) override
    {
        Ota::abortUpload();
    }

    void handle(const Net::HttpRequest & req, Net::HttpResponse & res) override
    {
        using Method = Net::HttpRequest::Method;

        if(req.pathIs("/") || req.pathIs("/index.html"))
        {
            if(req.method != Method::Get)
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
                return;
            }
            res.setContentType("text/html; charset=utf-8");
            res.setBody(WebPage::indexHtmlGz, sizeof(WebPage::indexHtmlGz), true);
        }
        else if(req.pathIs("/api/status"))
        {
            if(req.method != Method::Get)
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
                return;
            }
            statusJson(res);
        }
        else if(req.pathIs("/api/counters/reset"))
        {
            if(req.method != Method::Post)
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
                return;
            }
            resetCounters(res);
        }
        else if(req.pathIs("/api/firmware"))
        {
            if(req.method == Method::Get)
            {
                firmwareJson(res);
            }
            else
            {
                // End of the upload (POST, see isUpload())
                if(uploadResult == Ota::Result::Ok)
                {
                    uploadResult = Ota::finishUpload();
                }
                else
                {
                    Ota::abortUpload();
                }
                otaResult(res, uploadResult);
            }
        }
        else if(req.pathIs("/api/can/filters"))
        {
            if(req.method == Method::Get)
            {
                canFiltersText(res);
            }
            else if(req.method == Method::Post)
            {
                postCanFilters(req, res);
            }
            else
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
            }
        }
        else if(req.pathIs("/api/firmware/confirm"))
        {
            if(req.method != Method::Post)
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
                return;
            }
            otaResult(res, Ota::confirm() ? Ota::Result::Ok : Ota::Result::FlashError);
        }
        else if(req.pathIs("/api/firmware/revert"))
        {
            if(req.method != Method::Post)
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
                return;
            }
            otaResult(res, Ota::revert());
        }
        else if(req.pathIs("/api/config"))
        {
            if(req.method == Method::Get)
            {
                configJson(res);
            }
            else if(req.method == Method::Post)
            {
                postConfig(req, res);
            }
            else
            {
                res.setStatus(405);
                res.print("Method Not Allowed");
            }
        }
        else
        {
            res.setStatus(404);
            res.print("Not Found");
        }
    }

private:
    Ota::Result uploadResult = Ota::Result::Ok;
};

constinit WebUi webUi;
Net::HttpServer::Buffers webBuffers;            // zero-initialised: .bss
constinit Net::HttpServer webServer(net, webUi, webBuffers);

} // namespace

void startWeb()
{
    webServer.begin(data.config.webPort);
}

void maintainWeb()
{
    webServer.poll();
    updateUptime();

    if(restartPending)
    {
        const uint32_t elapsed = net.millis() - restartRequested;
        if((webServer.idle() && elapsed > restartDelayMs) || elapsed > restartTimeoutMs)
        {
            Nvic::systemReset();
        }
    }
}
