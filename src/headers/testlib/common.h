#pragma once

#define VERSION "0.9.52"

#include "quit_result.h"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdarg.h>
#include <string>
#include <type_traits>
#include <vector>


#define LF ((char)10)
#define CR ((char)13)
#define TAB ((char)9)
#define SPACE ((char)' ')
#define EOFC (-1)

#ifdef __GNUC__
#define __TESTLIB_STATIC_ASSERT(condition)                                     \
  typedef void *__testlib_static_assert_type[(condition) ? 1 : -1]             \
      __attribute__((unused))
#else
#define __TESTLIB_STATIC_ASSERT(condition)                                     \
  typedef void *__testlib_static_assert_type[(condition) ? 1 : -1]
#endif
#define I64 "%lld"
#define U64 "%llu"
#ifdef _MSC_VER
#define NORETURN __declspec(noreturn)
#elif defined __GNUC__
#define NORETURN __attribute__((noreturn))
#else
#define NORETURN
#endif

#ifdef __GNUC__
__attribute__((format(printf, 1, 2)))
#endif
std::string testlib_format_(const char *fmt, ...);
std::string testlib_format_(const std::string fmt, ...);

const long long __TESTLIB_LONGLONG_MAX = 9223372036854775807LL;
const int __TESTLIB_MAX_TEST_CASE = 1073741823;
bool __testlib_hasTestCase;
int __testlib_testCase = -1;

void setTestCase(int testCase);

void unsetTestCase() {
  __testlib_hasTestCase = false;
  __testlib_testCase = -1;
}

NORETURN void __testlib_fail(const std::string &message);

template <typename C> inline bool isEof(C _c) {
  return _c == EOFC || _c == C(EOFC);
}

template <typename C> inline bool isEoln(C _c) {
  return (_c == LF || _c == CR);
}

template <typename C> inline bool isBlanks(C _c) {
  return (_c == LF || _c == CR || _c == SPACE || _c == TAB);
}

inline std::string trim(const std::string &s) {
  if (s.empty())
    return s;

  int left = 0;
  while (left < int(s.length()) && isBlanks(s[left]))
    left++;
  if (left >= int(s.length()))
    return "";

  int right = int(s.length()) - 1;
  while (right >= 0 && isBlanks(s[right]))
    right--;
  if (right < 0)
    return "";

  return s.substr(left, right - left + 1);
}

enum TMode { _input, _output, _answer };

/* Outcomes 6-15 are reserved for future use. */
enum TResult {
  _ok = quit_result::ok,
  _wa = quit_result::wa,
  _pe = quit_result::pe,
  _fail = quit_result::fail,
  _dirt = quit_result::dirt,
  _points = quit_result::points,
  _unexpected_eof = quit_result::unexpected_eof,
  _partially = quit_result::partially
};

enum TTestlibMode {
  _unknown,
  _checker,
  _validator,
  _generator,
  _interactor,
  _scorer
};

#define _pc(exitCode) (TResult(_partially + (exitCode)))

void setTestCase(int testCase) {
  static bool first_run = true;
  static bool zero_based = false;

  if (first_run && testCase == 0)
    zero_based = true;

  if (zero_based)
    testCase++;

  __testlib_hasTestCase = true;
  __testlib_testCase = testCase;

  first_run = false;
}

// Size the buffer per call rather than reserving 16 MiB in WASM linear memory.
static inline std::string __testlib_vformat(const char *fmt, va_list args) {
  va_list copy;
  va_copy(copy, args);
  int length = std::vsnprintf(nullptr, 0, fmt, copy);
  va_end(copy);
  if (length < 0)
    __testlib_fail("format(): formatting failed");
  std::string text(std::min(length, 16777215), '\0');
  std::vsnprintf(text.data(), text.size() + 1, fmt, args);
  return text;
}

#define FMT_TO_RESULT(fmt, cstr, result)                                       \
  va_list _ap;                                                                 \
  va_start(_ap, fmt);                                                          \
  std::string result = __testlib_vformat(cstr, _ap);                           \
  va_end(_ap)

#ifdef __GNUC__
__attribute__((format(printf, 1, 2)))
#endif
std::string testlib_format_(const char *fmt, ...) {
  FMT_TO_RESULT(fmt, fmt, result);
  return result;
}

std::string testlib_format_(const std::string fmt, ...) {
  FMT_TO_RESULT(fmt, fmt.c_str(), result);
  return result;
}

#if defined(__cpp_lib_format)
#define TESTLIB_INTERNAL_HAS_STD_FORMAT
#elif (defined(__cplusplus) && __cplusplus >= 202002L) ||                      \
    (defined(_MSVC_LANG) && _MSVC_LANG >= 202002L)
#if defined(__has_include)
#if __has_include(<format>)
#define TESTLIB_INTERNAL_HAS_STD_FORMAT
#endif
#endif
#endif

#ifdef TESTLIB_INTERNAL_HAS_STD_FORMAT
// Copies the arguments once, so both passes see the same values (%n). The
// trailing 0 is ignored by snprintf and keeps -Wformat-security quiet for a
// format without arguments.
template <typename... Args>
std::string __testlib_format_values(const char *_fmt, Args... _args) {
  int _size = std::snprintf(NULL, 0, _fmt, _args..., 0);
  if (_size < 0)
    __testlib_fail("format(): formatting failed");
  std::vector<char> _buffer(size_t(_size) + 1);
  int _written =
      std::snprintf(_buffer.data(), _buffer.size(), _fmt, _args..., 0);
  if (_written < 0)
    __testlib_fail("format(): formatting failed");
  return std::string(_buffer.data());
}

template <typename... Args>
std::string format(const char *_fmt, Args &&..._args) {
  return __testlib_format_values(_fmt, _args...);
}

template <typename... Args>
std::string format(const std::string _fmt, Args &&..._args) {
  return __testlib_format_values(_fmt.c_str(), _args...);
}
#else
#ifdef __GNUC__
__attribute__((format(printf, 1, 2)))
#endif
std::string format(const char *fmt, ...) {
  FMT_TO_RESULT(fmt, fmt, result);
  return result;
}

std::string format(const std::string fmt, ...) {
  FMT_TO_RESULT(fmt, fmt.c_str(), result);
  return result;
}
#endif

#undef TESTLIB_INTERNAL_HAS_STD_FORMAT
