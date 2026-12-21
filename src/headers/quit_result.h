#pragma once

// It is same with TResult of testlib.h for compatibility
/* Outcomes 6-15 are reserved for future use. */
namespace quit_result {
constexpr int ok = 0;
constexpr int wa = 1;
constexpr int pe = 2;
constexpr int fail = 3;
constexpr int dirt = 4;
constexpr int points = 5;
constexpr int unexpected_eof = 8;
constexpr int partially = 16;
}; // namespace quit_result
