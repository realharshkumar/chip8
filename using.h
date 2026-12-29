#pragma once

#include <cinttypes>
#include <string>
#include <array>
#include <stdexcept>
#include <stack>

using u8 = uint8_t;
using u16 = uint16_t;

using ram = std::array<u8, 4096>;
using nibble_2 = std::pair<u8, u8>;
using key_info = std::pair<bool, u8>;
using nibble_4 = std::array<u8, 4>;
using pixels = std::array<bool, 64*32>;
using stack = std::stack<u16>;