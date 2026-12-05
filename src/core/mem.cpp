#include "../../headers/core/mem.hpp"


Allocator heap;


ptr alloc(i64 size, ...) {
  ptr p = malloc(size);
  if (p == nullptr) {
    mhlibError("%s malloc error: %ld", __FUNCTION__, size);
    return nullptr;
  }
  return p;
}

ptr resize(ptr old, i64 size, ...) {
  ptr new_p = realloc(old, size);
  if (new_p == nullptr) {
    mhlibError("%s realloc error: %ld", __FUNCTION__, size);
    return nullptr;
  }
  return nullptr;
}

ptr alloc_zero(i64 size, ...) {

  ptr p = malloc(size);
  if (p == nullptr) {
    mhlibError("%s malloc error: %ld", __FUNCTION__, size);
    return nullptr;
  }
  memset(p, 0, size);
  return p;
}

void dealloc(ptr p, ...) {
  if (p != nullptr) {
    free(p);
  }
}
