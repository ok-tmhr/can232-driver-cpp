#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <span>
#include <tuple>

namespace can {

enum class Return { OK, ERROR, UNEXPECTED };

constexpr uint8_t CR = '\r';
constexpr uint8_t BELL = '\a';

inline bool is_hex_digits(std::span<const uint8_t> values) {
  return std::ranges::all_of(values,
                             [](uint8_t c) { return std::isxdigit(c); });
}

inline uint8_t from_hex(uint8_t value) {
  if (value >= '0' && value <= '9') {
    return value - '0';
  }
  if (value >= 'A' && value <= 'F') {
    return value - 'A';
  } else
    return 0xFF;
}

inline uint16_t from_hex(std::span<const uint8_t> values) {
  uint16_t out{};
  out |= (from_hex(values[0]) << 12);
  out |= (from_hex(values[1]) << 8);
  out |= (from_hex(values[2]) << 4);
  out |= (from_hex(values[3]));
  return out;
}

inline Return decode(std::span<const uint8_t> response) {
  switch (response[0]) {
  case CR:
    return Return::OK;
  case BELL:
    return Return::ERROR;
  default:
    return Return::UNEXPECTED;
  }
}

inline Return decode_setup(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_open(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_listen(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_close(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_set_auto_poll(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_filter_mode(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_acn_register(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_amn_register(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_setup_uart(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_set_time_stamp(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_set_auto_startup(std::span<const uint8_t> response) {
  return decode(response);
}

inline Return decode_transmit_standard_frame(std::span<const uint8_t> response,
                                             bool auto_poll) {
  if (auto_poll) {
    if (response[0] == 'z' && response[1] == CR) {
      return Return::OK;
    } else if (response[0] == BELL) {
      return Return::ERROR;
    }
    return Return::UNEXPECTED;
  }
  return decode(response);
}

inline Return decode_transmit_extended_frame(std::span<const uint8_t> response,
                                             bool auto_poll) {
  if (auto_poll) {
    if (response[0] == 'Z' && response[1] == CR) {
      return Return::OK;
    } else if (response[0] == BELL) {
      return Return::ERROR;
    }
    return Return::UNEXPECTED;
  }
  return decode(response);
}

inline Return
decode_transmit_standard_rtr_frame(std::span<const uint8_t> response,
                                   bool auto_poll) {
  return decode_transmit_standard_frame(response, auto_poll);
}

inline Return
decode_transmit_extended_rtr_frame(std::span<const uint8_t> response,
                                   bool auto_poll) {
  return decode_transmit_extended_frame(response, auto_poll);
}

inline std::tuple<Return, uint8_t>
decode_flag(std::span<const uint8_t> response) {
  if (response[0] == 'F' && is_hex_digits(response.subspan<1, 2>()) &&
      response[3] == CR) {
    return {Return::OK, from_hex(response[2])};
  }
  if (response[0] == BELL) {
    return {Return::ERROR, 0xFF};
  }
  return {Return::UNEXPECTED, 0xFF};
}

inline std::tuple<Return, std::span<const uint8_t>>
decode_version(std::span<const uint8_t> response) {
  if (response[0] == 'V' && response[5] == CR &&
      is_hex_digits(response.subspan(1, 4))) {
    return {Return::OK, response.subspan(1, 4)};
  }
  return {Return::UNEXPECTED, {}};
}

inline std::tuple<Return, std::span<const uint8_t>>
decode_serial(std::span<const uint8_t> response) {
  if (response[0] == 'N' && is_hex_digits(response.subspan<1, 4>()) &&
      response[5] == CR) {
    return {Return::OK, response.subspan(1, 4)};
  }
  return {Return::UNEXPECTED, {}};
}

inline std::tuple<Return, uint16_t>
decode_poll_single(std::span<const uint8_t> frame,
                   std::span<const uint8_t> response, const bool time_stamp) {
  if (response[0] == CR) {
    return {Return::OK, {}};
  }
  if (response[0] == BELL) {
    return {Return::ERROR, {}};
  }
  if (time_stamp) {
    if (std::ranges::equal(frame, response.subspan(0, frame.size()))) {
      return {Return::OK, from_hex(response.subspan(frame.size()))};
    }
  } else {
    if (std::ranges::equal(frame, response)) {
      return {Return::OK, {}};
    }
  }
  return {Return::UNEXPECTED, {}};
}

inline std::tuple<Return, uint16_t>
decode_poll_line(std::span<const uint8_t> frame,
                 std::span<const uint8_t> response, const bool time_stamp) {
  if (response[0] == 'A' && response[1] == CR) {
    return {Return::OK, {}};
  }
  if (response[0] == BELL) {
    return {Return::ERROR, {}};
  }
  if (time_stamp) {
    if (std::ranges::equal(frame, response.subspan(0, frame.size()))) {
      return {Return::OK, from_hex(response.subspan(frame.size()))};
    }
  } else {
    if (std::ranges::equal(frame, response)) {
      return {Return::OK, {}};
    }
  }
  return {Return::UNEXPECTED, {}};
}

} // namespace can