#include <mh/testing.hpp>
#include <mh/containers/map.hpp>
#include <stdio.h>


void increase_key(i8 *key) {
  i32 i = 9;
  while(true) {
    if (key[i] < '9') {
      key[i]++;
      break;
    } else {
      key[i] = '0';
    }
  }
}



TEST(map_create_test) {
  i8 key[64] = {0};
  strcpy(key, "Key0000001");

  Map<i8 *, u32> m(MAP_STRING_HASH);

  for(u32 i = 0; i < 1000; i++) {
    i8 *k = cast<i8 *>(heap.alloc(strlen(key) + 1));
    strcpy(k, key);
    m.push(k, i);
    increase_key(key);
  }
  strcpy(key, "Key0000001");
  for(u32 i = 0; i < 1000; i++) {
    auto res = m[key];
    heap.dealloc(&res);
  }
}


TEST_LIST(map_create_test)




