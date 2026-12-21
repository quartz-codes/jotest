#include <stdint.h>

extern "C" {
    __attribute__((import_module("JOT_checker_v1"), import_name("read")))
    uint32_t checker_read(uint32_t id, void* ptr, uint32_t size);

    __attribute__((import_module("JOT_checker_v1"), import_name("peek")))
    uint32_t checker_read_peek(uint32_t id, void* ptr, uint32_t size);

    __attribute__((import_module("JOT_checker_v1"), import_name("get_size")))
    uint32_t checker_get_size(uint32_t id);
}