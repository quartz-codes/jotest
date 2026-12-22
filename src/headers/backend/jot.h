#include "abi/jot.h"
#include <iostream>
#include <unistd.h>

namespace jotest {
void quit(int result, std::string reason) {
  std::cerr << reason;
  exit(result);
}

class ReadStream {
private:
  uint32_t id;

public:
  explicit ReadStream(uint32_t id) : id(id) {}

  uint32_t read(void *ptr, uint32_t size) {
    return checker_read(this->id, ptr, size);
  }
  uint32_t peek(void *ptr, uint32_t size) {
    return checker_read_peek(this->id, ptr, size);
  }
  uint32_t get_size() { return checker_get_size(this->id); }
};

struct CheckerReadStreams {
  ReadStream in;
  ReadStream out;
  ReadStream ans;
};

inline CheckerReadStreams get_checker_read_stream(int /*argc*/,
                                                  char * /*argv*/[]) {
  // JOT_checker_v1 uses fixed stream IDs and does not need command-line
  // arguments.
  return {ReadStream(0), ReadStream(1), ReadStream(2)};
}
} // namespace jotest
