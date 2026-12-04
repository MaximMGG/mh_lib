#ifndef MH_MEM_HPP
#define MH_MEM_HPP

#include "types.hpp"
#include "error.hpp"
#include <stdlib.h>

struct Allocator {
    ptr  alloc(u64 size) {
        ptr p = malloc(size);
        if (p == nullptr) {
          errorPrintError("MH LIB ERROR:""%s malloc error: %ld", __FUNCTION__, size);
          return nullptr;
        }
        return p;
    }
    ptr  resize(ptr old, u64 size);
    ptr  alloc_zero(u64 size);
    void dealloc(ptr old);
    Allocator();
    ~Allocator();
};

extern Allocator *__allocator;

#define make(type, ...) __allocator.alloc(sizeof(type))

#endif //
