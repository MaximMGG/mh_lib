#include "../headers/testing.hpp"
#include "../headers/core/mem.hpp"
#include <string.h>
#include <stdio.h>

class Dog {
public:
  i8 *m_name;
  i32 m_age;

  Dog(const char *name, i32 age) {
    u32 name_len = strlen(name);
    m_name = cast<i8 *>(heap.alloc(name_len + 1));
    strcpy(m_name, name);
    m_age = age;
    printf("Dog with name %s constructed\n", name);
  }

  ~Dog() {
    printf("Dog with name %s going to destructed\n", m_name);
    heap.dealloc(m_name);
  }
};

TEST(mem_make_test) {
  Dog *d = heap.make<Dog>("Piter", 12);
  printf("We constructed the dog: %s\n", d->m_name);
  heap.destroy(d);
}

TEST(arena_test) {
  // Allocator arena;
  Arena_Allocator arena(4096, ARENA_GROWING, heap);

  i32 *a = cast<i32 *>(arena.alloc(sizeof(i32)));

  i32 **arr = arena.make_many<i32 *>(640000);
  for(i32 i = 0; i < 640000; i++) {
    arr[i] = arena.make<i32>();
  }

  for(i32 i = 0; i < 640000; i++) {
    arena.dealloc(arr[i]);
  }

  arena.dealloc(arr);
  arena.dealloc(a);
}


TEST_LIST(mem_make_test, arena_test)
