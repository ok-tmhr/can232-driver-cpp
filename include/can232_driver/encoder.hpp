#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace can {

constexpr uint8_t CR = '\r';

enum class AutoStartup : uint8_t {
  DEFAULT = '0',
  NORMAL = '1',
  LISTEN = '2',
};

enum class Flag : uint8_t {
  OFF = '0',
  ON = '1',
};

enum class UARTBaud : uint8_t {
  B230400 = '0',
  B115200 = '1',
  B57600 = '2',
  B38400 = '3',
  B19200 = '4',
  B9600 = '5',
  B2400 = '6',
};

enum class FilterMode : uint8_t {
  DUAL = '0',
  SINGLE = '1',
};

enum class Bitrate : uint8_t {
  B10K = '0',
  B20K = '1',
  B50K = '2',
  B100K = '3',
  B125K = '4',
  B250K = '5',
  B500K = '6',
  B800K = '7',
  B1000K = '8',
};

struct Packet {
  static constexpr size_t MAX_SIZE = 27;
  std::array<uint8_t, MAX_SIZE> buf{};
  uint8_t size = 0;

  constexpr std::span<const uint8_t> bytes() const {
    return {buf.data(), size};
  }

  constexpr Packet &put(uint8_t c) {
    buf[size++] = c;
    return *this;
  }

  template <size_t Digits> constexpr Packet &hex(uint32_t v) {
    for (size_t i = Digits; i-- > 0;) {
      put("0123456789ABCDEF"[(v >> (4 * i)) & 0xF]);
    }
    return *this;
  }
};

namespace detail {
constexpr Packet cmd(char c) { return Packet{}.put(c).put(CR); }
template <class E>
concept Uint8Enum =
    std::is_enum_v<E> && std::same_as<std::underlying_type_t<E>, uint8_t>;
template <Uint8Enum E> constexpr Packet cmd(char c, E v) {
  return Packet{}.put(c).put(static_cast<uint8_t>(v)).put(CR);
}

constexpr Packet cmd(char c, const std::array<uint8_t, 4> &r) {
  Packet p{};
  p.put(c);
  for (const auto &v : r) {
    p.hex<2>(v);
  }
  return p.put(CR);
}
} // namespace detail

constexpr Packet encode_open() { return detail::cmd('O'); }
constexpr Packet encode_listen() { return detail::cmd('L'); }
constexpr Packet encode_close() { return detail::cmd('C'); }
constexpr Packet encode_poll_single() { return detail::cmd('P'); }
constexpr Packet encode_poll_all() { return detail::cmd('A'); }
constexpr Packet encode_flag() { return detail::cmd('F'); }
constexpr Packet encode_version() { return detail::cmd('V'); }
constexpr Packet encode_number() { return detail::cmd('N'); }

constexpr Packet encode_setup_bitrate(Bitrate b) { return detail::cmd('S', b); }
constexpr Packet encode_set_auto_poll(Flag v) { return detail::cmd('X', v); }
constexpr Packet encode_filter_mode(FilterMode m) {
  return detail::cmd('W', m);
}
constexpr Packet encode_setup_uart(UARTBaud b) { return detail::cmd('U', b); }
constexpr Packet encode_set_time_stamp(Flag v) { return detail::cmd('Z', v); }
constexpr Packet encode_auto_startup(AutoStartup m) {
  return detail::cmd('Q', m);
}

constexpr Packet encode_setup_bitrate(const uint8_t btr0, const uint8_t btr1) {
  return Packet{}.put('s').hex<2>(btr0).hex<2>(btr1).put(CR);
}

constexpr Packet encode_set_acn_register(const std::array<uint8_t, 4> &r) {
  return detail::cmd('M', r);
}

constexpr Packet encode_set_amn_register(const std::array<uint8_t, 4> &r) {
  return detail::cmd('m', r);
}

constexpr Packet encode_transmit_standard_rtr_frame(const uint16_t id,
                                                    const uint8_t dlc) {
  return Packet{}.put('r').hex<3>(id).hex<1>(dlc).put(CR);
}

constexpr Packet encode_transmit_extended_rtr_frame(const uint32_t id,
                                                    const uint8_t dlc) {
  return Packet{}.put('R').hex<8>(id).hex<1>(dlc).put(CR);
}

constexpr Packet
encode_transmit_standard_frame(const uint16_t id, const uint8_t dlc,
                               const std::array<uint8_t, 8> data) {
  Packet p{};
  p.put('t');
  p.hex<3>(id);
  p.hex<1>(dlc);
  for (size_t i = 0; i < dlc; ++i) {
    p.hex<2>(data[i]);
  }
  p.put(CR);
  return p;
}

constexpr Packet
encode_transmit_extended_frame(const uint32_t id, const uint8_t dlc,
                               const std::span<uint8_t, 8> data) {
  Packet p{};
  p.put('T');
  p.hex<8>(id);
  p.hex<1>(dlc);
  for (size_t i = 0; i < dlc; ++i) {
    p.hex<2>(data[i]);
  }
  p.put(CR);
  return p;
}

} // namespace can