#include "../../headers/containers/map.hpp"
#include <string.h>

u64 map_number_hash_func(ptr p, u64 num_size) {
    u64 num = *cast<u64 *>(p);
    num += 0x2e3779b97f4a7c15ULL;
    num = (num ^ (num >> 30)) * 0xbf58476d1ce4e5b9ULL;
    num = (num ^ (num >> 27)) * 0x94d049bb133111ebULL;
    return num ^ (num >> 31);
}

u64 map_raw_string_hash_func(ptr p, u64 num_size) {
    i8 **_p = cast<i8 **>(p);
    u32 len = strlen(*_p);
    u64 hash = 14695981039346656037ULL;
    for(u32 i = 0; i < len; i++) {
        hash ^= (*_p)[i];
        hash *= 109951162811ULL;
    }
    return hash;
}

u64 map_struct_hash_func(ptr p, u64 size) {
    ptr *_s = cast<ptr *>(p);
    i8 *s = cast<i8 *>(*_s);

    u64 hash = 14695981039346656037ULL;
    for(u32 i = 0; i < size; i++) {
        hash ^= s[i];
        hash *= 109951162811ULL;
    }
    return hash;
}
template <typename K, typename V>
Map::Map<K, V>(u64 (*hash_func)(ptr, u64), Allocator al) {


}

