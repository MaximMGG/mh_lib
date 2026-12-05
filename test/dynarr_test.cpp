
#include "../headers/testing.hpp"
#include "../headers/core/array.hpp"


TEST(dynarr_create_test) {
    DynArr<i32> arr;

    for(i32 i = 0; i < 10; i++) {
        arr.append(i);
    }

    assertEql(arr.len, 10);
}


TEST_LIST(dynarr_create_test)
