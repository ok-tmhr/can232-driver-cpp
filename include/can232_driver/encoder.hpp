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

template <class E>
concept Uint8Enum =
    std::is_enum_v<E> && std::same_as<std::underlying_type_t<E>, uint8_t>;
struct Packet {
  static constexpr size_t MAX_SIZE = 27;
  std::array<uint8_t, MAX_SIZE> buf{};
  uint8_t size = 0;

  constexpr Packet() = default;
  explicit constexpr Packet(char cmd) { put(cmd); }

  constexpr std::span<const uint8_t> bytes() const {
    return {buf.data(), size};
  }

  constexpr Packet &put(uint8_t c) {
    buf[size++] = c;
    return *this;
  }

  constexpr Packet &end() { return put(CR); }

  template <size_t Digits> constexpr Packet &hex(uint32_t v) {
    for (size_t i = Digits; i-- > 0;) {
      put("0123456789ABCDEF"[(v >> (4 * i)) & 0xF]);
    }
    return *this;
  }

  template <size_t N> constexpr Packet hex(const std::array<uint8_t, N> &data) {
    for (const auto &d : data) {
      hex<2>(d);
    }
    return *this;
  }

  template <Uint8Enum E> constexpr Packet &put(E v) {
    put(static_cast<uint8_t>(v));
    return *this;
  }
};

namespace detail {

constexpr Packet cmd(char c, const std::array<uint8_t, 4> &r) {
  Packet p{};
  p.put(c);
  for (const auto &v : r) {
    p.hex<2>(v);
  }
  return p.end();
}

} // namespace detail

constexpr Packet encode_open() { return Packet('O').end(); }
constexpr Packet encode_listen() { return Packet('L').end(); }
constexpr Packet encode_close() { return Packet('C').end(); }
constexpr Packet encode_poll_single() { return Packet('P').end(); }
constexpr Packet encode_poll_all() { return Packet('A').end(); }
constexpr Packet encode_flag() { return Packet('F').end(); }
constexpr Packet encode_version() { return Packet('V').end(); }
constexpr Packet encode_number() { return Packet('N').end(); }

constexpr Packet encode_setup_bitrate(Bitrate b) {
  return Packet('S').put(b).end();
}
constexpr Packet encode_set_auto_poll(Flag v) {
  return Packet('X').put(v).end();
}
constexpr Packet encode_filter_mode(FilterMode m) {
  return Packet('W').put(m).end();
}
constexpr Packet encode_setup_uart(UARTBaud b) {
  return Packet('U').put(b).end();
}
constexpr Packet encode_set_time_stamp(Flag v) {
  return Packet('Z').put(v).end();
}
constexpr Packet encode_auto_startup(AutoStartup m) {
  return Packet('Q').put(m).end();
}

constexpr Packet encode_setup_bitrate(const std::array<uint8_t, 2> btr) {
  return Packet('s').hex(btr).end();
}

constexpr Packet encode_set_acn_register(const std::array<uint8_t, 4> &r) {
  return Packet('M').hex(r).end();
}

constexpr Packet encode_set_amn_register(const std::array<uint8_t, 4> &r) {
  return Packet('m').hex(r).end();
}

template <uint16_t ID, uint8_t DLC> constexpr Packet encode_transmit_rtr() {
  return Packet('r').hex<3>(ID).hex<1>(DLC).end();
}

template <uint32_t ID, uint8_t DLC> constexpr Packet encode_transmit_rtr() {
  return Packet('R').hex<8>(ID).hex<1>(DLC).end();
}

template <uint16_t ID, uint8_t DLC>
constexpr Packet encode_transmit(const std::array<uint8_t, DLC> data) {
  return Packet('t').hex<3>(ID).hex<1>(DLC).hex(data).end();
}

template <uint32_t ID, uint8_t DLC>
constexpr Packet encode_transmit(const std::array<uint8_t, DLC> data) {
  return Packet('T').hex<8>(ID).hex<1>(DLC).hex(data).end();
}

} // namespace can