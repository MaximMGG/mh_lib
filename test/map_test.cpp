#include <mh/testing.hpp>
#include <mh/containers/map.hpp>
#include <stdio.h>


TEST(map_create_test) {
  const i8 *k1 = "Key1";
  u32 v1 = 123123;

  Map<const i8 *, u32> m(MAP_STRING_HASH);

  m.push(k1, v1);


  auto res = m["Key1"];

  printf("Val: %d\n", &res);
}


TEST_LIST(map_create_test)




