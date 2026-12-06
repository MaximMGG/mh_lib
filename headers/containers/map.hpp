#ifndef MH_LIB_MAP_HPP
#define MH_LIB_MAP_HPP
#include "../core/types.hpp"
#include "../core/array.hpp"

#define DEFAULT_BUCKET_SIZE 32

u64 map_number_hash_func(ptr p, u64 num_size);
u64 map_raw_string_hash_func(ptr p, u64 num_size);
u64 map_raw_struct_hash_func(ptr p, u64 size);

#define MAP_NUMBER_HASH map_number_hash_func
#define MAP_STRING_HASH map_raw_string_hash_func
#define MAP_DEFAULT_HASH map_raw_struct_hash_func
template <typename K, typename V>
class Map {
public:
    u32 len;
    Map(u64 (*hash_func)(ptr, u64) = MAP_DEFAULT_HASH, Allocator al = heap) {
      m_buckets = al.make<DynArr<Bucket>>(al);
      for(u32 i = 0; i < DEFAULT_BUCKET_SIZE; i++) {
        Bucket *t = al.make<Bucket>();
        t->key = al.make<DynArr<K>>(al);
        t->val = al.make<DynArr<V>>(al);
        t->hash = al.make<DynArr<u64>>(al);
        m_buckets.append(t);
      }

    }
    ~Map() {
      for(u32 i = 0; i < m_buckets.len; i++) {
        Bucket *cur = m_buckets[i];
        al.destroy(cur->key);
        al.destroy(cur->val);
        al.destroy(cur->hash);
        al.destroy(cur);
      }
      al.destroy(m_buckets);
    }

    void push(K key, V val);
    Optional<V> operator[](K key);

private:
typedef struct {
    DynArr<K> *key;
    DynArr<V> *val;
    DynArr<u64> *hash;
} Bucket;

DynArr<Bucket *> m_buckets;
u64 (*hash_func)(ptr, u64);
Allocator al;
};

#endif //MH_LIB_MAP_HPP
