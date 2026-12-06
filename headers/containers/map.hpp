#ifndef MH_LIB_MAP_HPP
#define MH_LIB_MAP_HPP
#include "../core/types.hpp"
#include "../core/array.hpp"

#define DEFAULT_BUCKET_SIZE 32

u64 map_number_hash_func(ptr p, u64 num_size);
u64 map_raw_string_hash_func(ptr p, u64 num_size);


template <typename K, typename V>
class Map {
public:
    u32 len;
    Map(Allocator al = heap) {
        m_buckets = DynArr<Bucket>(DEFAULT_BUCKET_SIZE, al);
        for(u32 i = 0; i < DEFAULT_BUCKET_SIZE; i++) {
            m_buckets[i] = Bucket{.key = DynArr<K>(al), .val = DynArr<V>(al), .hash = DynArr<u64>(al)};
        }
        this->len = 0;
    }
    ~Map() {}
    void push(K key, V val) {

    }

private:
typedef struct {
    DynArr<K> key;
    DynArr<V> val;
    DynArr<u64> hash;
} Bucket;

DynArr<Bucket> m_buckets;
};

#endif //MH_LIB_MAP_HPP
