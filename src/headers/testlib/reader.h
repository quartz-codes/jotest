#pragma once

#include "backend/jot.h"
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <optional>
#include <string>
#include <vector>

namespace jotest {
// Keep lookahead and pushback local: the ABI has no seek operation. An int
// represents either an unsigned byte or EOF, including on unsigned-char
// targets.
class Reader {
  std::optional<ReadStream> stream;
  std::string buffer;
  std::vector<unsigned char> pushed;
  size_t pos = 0;
  size_t end = 0;
  int line = 1;

public:
  Reader() = default;
  explicit Reader(ReadStream stream) : stream(std::move(stream)) {}
  explicit Reader(std::string content) : buffer(std::move(content)), end(buffer.size()) {}

  uint32_t size() { return stream ? stream->get_size() : buffer.size(); }
  int getLine() const { return line; }

  int curChar() {
    if (!pushed.empty())
      return pushed.back();
    if (pos == end) {
      if (!stream)
        return EOF;
      buffer.resize(8192);
      end = stream->read(buffer.data(), buffer.size());
      pos = 0;
      if (end == 0) {
        stream.reset();
        return EOF;
      }
    }
    return static_cast<unsigned char>(buffer[pos]);
  }

  int nextChar() {
    int c = curChar();
    if (c != EOF) {
      if (pushed.empty())
        ++pos;
      else
        pushed.pop_back();
      if (c == '\n')
        ++line;
    }
    return c;
  }

  void skipChar() { nextChar(); }
  bool eof() { return curChar() == EOF; }

  void unreadChar(int c) {
    if (c != EOF) {
      pushed.push_back(static_cast<unsigned char>(c));
      if (c == '\n')
        --line;
    }
  }
};
} // namespace jotest
