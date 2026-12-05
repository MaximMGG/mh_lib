#include "../../headers/core/mem.hpp"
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


i32 main() {
  Dog *d = heap.make<Dog>("Piter", 32);
  printf("We constructed dog: %s\n", d->m_name);
  heap.destroy(d);
  return 0;
}
