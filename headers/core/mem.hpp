#ifndef MH_MEM_HPP
#define MH_MEM_HPP

#include "types.hpp"
#include "error.hpp"
#include <stdlib.h>


class _Allocator {

public:
  template <typename T>
  T *make() {
    T *p = (T *)malloc(sizeof(T));
    return p;
  }

};


typedef struct Allocator {
  ptr (*alloc)(struct Allocator, i64 size, ...);
  ptr (*resize)(struct Allocator, ptr old, i64 size, ...);
  ptr (*alloc_zero)(struct Allocator, i64 size, ...);
  void (*dealloc)(struct Allocator, ptr p, ...);
} Allocator;

ptr alloc(i64 size, ...);
ptr resize(ptr old, i64 size, ...);
ptr alloc_zero(i64 size, ...);
void dealloc(ptr p, ...);

extern Allocator *__allocator;


#define ALLOC()

#define make(type) __allocator->alloc(__allocator, sizeof(type), __FILE__, __FUNCTION__, __LINE__)
#define amake(allocator, type) allocator->alloc(sizeof(type), __FILE__, __FUNCTION__, __LINE__)
#define make_many(type, size) __allocator->alloc(__allocator, sizeof(type) * size, __FILE__, __FUNCTION__, __LINE__)
#define amake_many(allocator, type, size) allocator->alloc(allocator, sizeof(type) * size, __FILE__, __FUNCTION__, __LINE__)


typedef struct {

} Arena_Allocator;


#endif //
