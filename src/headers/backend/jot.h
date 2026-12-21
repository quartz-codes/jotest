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
  ReadStream(uint32_t id) : id(id) {}

  uint32_t read(void *ptr, uint32_t size) {
    return checker_read(this->id, ptr, size);
  }
  uint32_t peek(void *ptr, uint32_t size) {
    return checker_read_peek(this->id, ptr, size);
  }
  uint32_t get_size() { return checker_get_size(this->id); }
};
} // namespace jotest
