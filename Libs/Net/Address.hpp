/**
* @file     Address.hpp
* @brief    IPv4 and MAC address types of the network stack.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_ADDRESS_HPP_
#define NET_ADDRESS_HPP_

#include <array>
#include <cstdint>

namespace Net
{

/// IPv4 address in network order (octets[0] is the first octet of "a.b.c.d").
struct Ip4
{
    std::array<uint8_t, 4> octets{};

    constexpr Ip4() = default;
    constexpr Ip4(uint8_t a, uint8_t b, uint8_t c, uint8_t d) : octets{a, b, c, d} {}

    constexpr bool operator==(const Ip4 &) const = default;
    constexpr bool isZero() const { return *this == Ip4{}; }

    static constexpr Ip4 any() { return {}; }
    static constexpr Ip4 broadcast() { return {255, 255, 255, 255}; }
};

using MacAddress = std::array<uint8_t, 6>;

/// Static or DHCP-provided interface configuration.
struct IpConfig
{
    Ip4 ip;
    Ip4 subnet;
    Ip4 gateway;
    Ip4 dns;
};

} // namespace Net

#endif /* NET_ADDRESS_HPP_ */
