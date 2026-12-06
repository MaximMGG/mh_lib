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
        m_buckets = DynArr<Bucket *>(DEFAULT_BUCKET_SIZE, al);
        for(u32 i = 0; i < DEFAULT_BUCKET_SIZE; i++) {
          Bucket *b = al.make<Bucket>();
          b->key = al.make<DynArr<K>>(al);
          b->val = al.make<DynArr<V>>(al);
          b->hash = al.make<DynArr<u64>>(al);
          m_buckets.append(b);
        }
        this->len = 0;
        this->hash_func = hash_func;
        this->al = al;
    }
    ~Map() {
      for(u32 i = 0; i < DEFAULT_BUCKET_SIZE; i++) {
        Bucket *b = m_buckets[i];
        this->al.destroy(b->key);
        this->al.destroy(b->val);
        this->al.destroy(b->hash);
        this->al.destroy(b);
      }
      this->al.destroy(m_buckets);
    }

    void push(K key, V val) {
      u64 hash = this->hash_func(&key, sizeof(K));
      u32 bucket_i = hash & (DEFAULT_BUCKET_SIZE - 1);
      for(u32 i = 0; i < m_buckets[bucket_i]->hash->len; i++) {
        if (hash == m_buckets[bucket_i]->hash[i]) {
          m_buckets[bucket_i]->val[i] = val;
          return;
        }
      }
      m_buckets[bucket_i]->key->append(key);
      m_buckets[bucket_i]->val->append(val);
      m_buckets[bucket_i]->hash->append(hash);
      this->len++;
    }

    Optional<V> operator[](K key) {
      u64 hash = this->hash_func(&key, sizeof(K));
      u32 bucket_i = hash & (DEFAULT_BUCKET_SIZE - 1);
      for(u32 i = 0; i < m_buckets[bucket_i]->hash->len; i++) {
        if (hash == m_buckets[bucket_i]->hash[i]) {
          return Optional<V>(&m_buckets[bucket_i]->val[i]);
        }
      }
    }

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
