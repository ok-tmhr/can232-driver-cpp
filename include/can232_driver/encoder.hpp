#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace can {

constexpr uint8_t CR = '\r';

constexpr uint8_t AUTO_STARTUP_DEFAULT = 0;
constexpr uint8_t AUTO_STARTUP_NORMAL = 1;
constexpr uint8_t AUTO_STARTUP_LISTEN = 2;

constexpr uint8_t SET_TIME_STAMP_OFF = 0;
constexpr uint8_t SET_TIME_STAMP_ON = 1;

constexpr uint8_t SETUP_UART_B230400 = 0;
constexpr uint8_t SETUP_UART_B115200 = 1;
constexpr uint8_t SETUP_UART_B57600 = 2;
constexpr uint8_t SETUP_UART_B38400 = 3;
constexpr uint8_t SETUP_UART_B19200 = 4;
constexpr uint8_t SETUP_UART_B9600 = 5;
constexpr uint8_t SETUP_UART_B2400 = 6;

constexpr uint8_t DUAL_FILTER_MODE = 0;
constexpr uint8_t SINGLE_FILTER_MODE = 1;

constexpr uint8_t SET_AUTO_POLL_OFF = 0;
constexpr uint8_t SET_AUTO_POLL_ON = 1;

constexpr uint8_t SETUP_10KB = 0;
constexpr uint8_t SETUP_20KB = 1;
constexpr uint8_t SETUP_50KB = 2;
constexpr uint8_t SETUP_100KB = 3;
constexpr uint8_t SETUP_125KB = 4;
constexpr uint8_t SETUP_250KB = 5;
constexpr uint8_t SETUP_500KB = 6;
constexpr uint8_t SETUP_800KB = 7;
constexpr uint8_t SETUP_1MB = 8;

constexpr uint8_t DLC0 = 0;
constexpr uint8_t DLC1 = 1;
constexpr uint8_t DLC2 = 2;
constexpr uint8_t DLC3 = 3;
constexpr uint8_t DLC4 = 4;
constexpr uint8_t DLC5 = 5;
constexpr uint8_t DLC6 = 6;
constexpr uint8_t DLC7 = 7;
constexpr uint8_t DLC8 = 8;

constexpr std::array<const uint8_t, 16> HEX_DIGITS = {
    '0', '1', '2', '3', '4', '5', '6', '7',
    '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

inline uint8_t to_hex(const uint8_t value) { return HEX_DIGITS[value & 0x0F]; }

inline void append_hex1(std::span<uint8_t> command, const uint8_t value,
                        const size_t offset) {
  command[offset] = to_hex((value & 0x0F));
}

inline void append_hex2(std::span<uint8_t> command, const uint8_t value,
                        const size_t offset) {
  command[offset] = to_hex(((value >> 4) & 0x0F));
  command[offset + 1] = to_hex((value & 0x0F));
}

inline void append_hex3(std::span<uint8_t> command, const uint16_t value,
                        const size_t offset) {
  command[offset] = to_hex(((value >> 8) & 0x0F));
  command[offset + 1] = to_hex(((value >> 4) & 0x0F));
  command[offset + 2] = to_hex((value & 0x0F));
}

inline void append_hex8(std::span<uint8_t> command, const uint32_t value,
                        const size_t offset) {
  command[offset] = to_hex(((value >> 28) & 0x0F));
  command[offset + 1] = to_hex(((value >> 24) & 0x0F));
  command[offset + 2] = to_hex(((value >> 20) & 0x0F));
  command[offset + 3] = to_hex(((value >> 16) & 0x0F));
  command[offset + 4] = to_hex(((value >> 12) & 0x0F));
  command[offset + 5] = to_hex(((value >> 8) & 0x0F));
  command[offset + 6] = to_hex(((value >> 4) & 0x0F));
  command[offset + 7] = to_hex((value & 0x0F));
}

inline std::array<const uint8_t, 2> encode_open() { return {'O', CR}; }
inline std::array<const uint8_t, 2> encode_listen() { return {'L', CR}; }
inline std::array<const uint8_t, 2> encode_close() { return {'C', CR}; }
inline std::array<const uint8_t, 2> encode_poll_single() { return {'P', CR}; }
inline std::array<const uint8_t, 2> encode_poll_all() { return {'A', CR}; }
inline std::array<const uint8_t, 2> encode_flag() { return {'F', CR}; }
inline std::array<const uint8_t, 2> encode_version() { return {'V', CR}; }
inline std::array<const uint8_t, 2> encode_number() { return {'N', CR}; }

inline std::array<const uint8_t, 3>
encode_setup_bitrate(const uint8_t n_bitrate) {
  return {'S', to_hex(n_bitrate), CR};
}
inline std::array<const uint8_t, 3> encode_set_auto_poll(const uint8_t enable) {
  return {'X', to_hex(enable), CR};
}
inline std::array<const uint8_t, 3> encode_filter_mode(const uint8_t mode) {
  return {'W', to_hex(mode), CR};
}
inline std::array<const uint8_t, 3> encode_setup_uart(const uint8_t n_baud) {
  return {'U', to_hex(n_baud), CR};
}
inline std::array<const uint8_t, 3>
encode_set_time_stamp(const uint8_t enable) {
  return {'Z', to_hex(enable), CR};
}
inline std::array<const uint8_t, 3> encode_auto_startup(const uint8_t mode) {
  return {'Q', to_hex(mode), CR};
}

inline std::array<uint8_t, 6> encode_setup_bitrate(const uint8_t btr0,
                                                   const uint8_t btr1) {
  std::array<uint8_t, 6> out{};
  out[0] = 's';
  append_hex2(out, btr0, 1);
  append_hex2(out, btr1, 3);
  out[5] = CR;
  return out;
}

inline std::array<uint8_t, 10> encode_set_acn_register(const uint8_t ac0,
                                                       const uint8_t ac1,
                                                       const uint8_t ac2,
                                                       const uint8_t ac3) {
  std::array<uint8_t, 10> out{};
  out[0] = 'M';
  append_hex2(out, ac0, 1);
  append_hex2(out, ac1, 3);
  append_hex2(out, ac2, 5);
  append_hex2(out, ac3, 7);
  out[9] = CR;
  return out;
}

inline std::array<uint8_t, 10> encode_set_amn_register(const uint8_t am0,
                                                       const uint8_t am1,
                                                       const uint8_t am2,
                                                       const uint8_t am3) {
  std::array<uint8_t, 10> out{};
  out[0] = 'm';
  append_hex2(out, am0, 1);
  append_hex2(out, am1, 3);
  append_hex2(out, am2, 5);
  append_hex2(out, am3, 7);
  out[9] = CR;
  return out;
}

inline std::array<uint8_t, 6>
encode_transmit_standard_rtr_frame(const uint16_t id, const uint8_t dlc) {
  std::array<uint8_t, 6> out{};
  out[0] = 'r';
  append_hex3(out, id, 1);
  append_hex1(out, dlc, 4);
  out[5] = CR;
  return out;
}

inline std::array<uint8_t, 11>
encode_transmit_extended_rtr_frame(const uint32_t id, const uint8_t dlc) {
  std::array<uint8_t, 11> out{};
  out[0] = 'R';
  append_hex8(out, id, 1);
  append_hex1(out, dlc, 9);
  out[10] = CR;
  return out;
}

template <uint8_t DLC>
inline std::array<uint8_t, 2 * DLC + 6>
encode_transmit_standard_frame(const uint16_t id, const uint8_t dlc,
                               const std::span<uint8_t, DLC> values) {
  std::array<uint8_t, 2 * DLC + 6> out{};
  out[0] = 't';
  append_hex3(out, id, 1);
  append_hex1(out, dlc, 4);
  for (size_t offset = 5; const auto &d : values) {
    append_hex2(out, d, offset);
    offset += 2;
  }
  out[out.size() - 1] = CR;
  return out;
}

template <uint8_t DLC>
inline std::array<uint8_t, 2 * DLC + 11>
encode_transmit_extended_frame(const uint32_t id, const uint8_t dlc,
                               const std::span<uint8_t, DLC> values) {
  std::array<uint8_t, 2 * DLC + 11> out{};
  out[0] = 'T';
  append_hex8(out, id, 1);
  append_hex1(out, dlc, 9);
  for (size_t offset = 10; const auto &d : values) {
    append_hex2(out, d, offset);
    offset += 2;
  }
  out[out.size() - 1] = CR;
  return out;
}

} // namespace can