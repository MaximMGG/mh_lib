#include "../headers/testing.hpp"
#include "../headers/core/array.hpp"
#include <stdio.h>


TEST(arena_dynarr_test) {
  Arena_Allocator arena;
  DynArr<i64> arr(arena);

  for(i32 i = 0; i < 1000; i++) {
    arr.append(i);
  }
  arr.remove_ordered(222);

  for(i32 i = 0; i < 1000; i++) {
    arr.append(i);
  }
  arr.remove_ordered(222);

  for(i32 i = 0; i < 1000; i++) {
    arr.append(i);
  }
  arr.remove_ordered(222);

  for(i32 i = 0; i < 1000; i++) {
    arr.append(i);
  }
  arr.remove_ordered(222);

  for(i32 i = 0; i < 1000; i++) {
    arr.append(i);
  }
  arr.remove_ordered(222);

  assertEql(arr.len, 4995);
  printf("Len of arr: %d\n", arr.len);
}


TEST(dynarr_insert_test) {
  DynArr<u32> arr;
  for(u32 i = 0; i < 12; i++) {
    arr.append(i);
  }

  arr.insert(999, 4);

  arr[0] = 777;

  u32 buf[4] = {8, 8, 8, 8};
  arr.insert(buf, 4, 1);

  arr.remove_ordered(arr.len - 1);
  arr.remove_unorderd(0);
  
  u32 arr2[] = {1, 2, 3};

  arr.append(arr2, 3);

  for(u32 i = 0; i < arr.len; i++) {
    printf("%d\n", arr[i]);
  }

  for(u32 i = 0; i < 10000; i++) {
    arr.append(buf, 4);
  }
}

TEST(dynarr_create_test) {
    DynArr<i32> arr;

    for(i32 i = 0; i < 10; i++) {
        arr.append(i);
    }

    assertEql(arr.len, 10);
}


TEST_LIST(dynarr_create_test, dynarr_insert_test, arena_dynarr_test)
