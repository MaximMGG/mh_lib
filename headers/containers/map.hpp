#ifndef MH_LIB_MAP_HPP
#define MH_LIB_MAP_HPP
#include "../core/types.hpp"

template <typename T, typename N>
class Map {
private:
    T *key_data;
    u32 key_data_len;
    u32 key_data_cap;
    N *val_data;
    u32 val_data_len;
    u32 val_data_cap;
};

#endif //MH_LIB_MAP_HPP
