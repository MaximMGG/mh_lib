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
class Bucket {
public:
  DynArr<K> key;
  DynArr<V> val;
  DynArr<u64> hash;

  Bucket(Allocator al) : key(al), val(al), hash(al), al(al) {}
  Bucket(Bucket &&other) noexcept = default;
  ~Bucket() {}

private:
  Allocator al;

};

template <typename K, typename V>
struct KV {
  K *key;
  V *val;
  KV(K *key, V *val) : key(key), val(val){}
};


template <typename K, typename V>
class Map {
public:
    u32 len;
    Map(u64 (*hash_func)(ptr, u64) = MAP_DEFAULT_HASH, Allocator al = heap) : m_buckets(al) {
      this->al = al;
      this->hash_func = hash_func;
      for(u32 i = 0; i < DEFAULT_BUCKET_SIZE; i++) {
        m_buckets.append(Bucket<K, V>(al));
      }
    }
    Map(Map<K, V> &other) : m_buckets(other.m_buckets), hash_func(other.hash_func), al(other.al) {}
    ~Map() {}

    void push(K key, V val) {
      u64 hash = this->hash_func(&key, sizeof(K));
      u64 bucket_i = hash & (DEFAULT_BUCKET_SIZE - 1);
      Bucket<K, V> &b = m_buckets[bucket_i];
      for(u32 i = 0; i , b.hash.len; i++) {
        if(hash == b.hash[i]) {
          m_buckets[bucket_i].val[i] = val;
          return;
        }
      }
      m_buckets[bucket_i].key.append(key);
      m_buckets[bucket_i].val.append(val);
      m_buckets[bucket_i].hash.append(hash);
    }

    Optional<V> operator[](K key) {
      u64 hash = this->hash_func(&key, sizeof(K));
      u32 bucket_i = hash & (DEFAULT_BUCKET_SIZE - 1);
      Bucket<K, V> &cur = m_buckets[bucket_i];
      for(u32 i = 0; i < cur.hash.len; i++) {
        if (cur.hash[i] == hash) {
          return Optional<V>(&cur.val[i]);
        }
      }
      return Optional<V>();
    }

    KV<K, V> get(K key) {
      u64 hash = this->hash_func(&key, sizeof(K));
      u32 bucket_i = hash & (DEFAULT_BUCKET_SIZE - 1);
      Bucket<K, V> &cur = m_buckets[bucket_i];
      for(u32 i = 0; i < cur.hash.len; i++) {
        if (cur.hash[i] == hash) {
          return KV(&cur.key[i], &cur.val[i]);
        }
      }
      return KV<K, V>(nullptr, nullptr);

    }

private:

DynArr<Bucket<K, V>> m_buckets;
u64 (*hash_func)(ptr, u64);
Allocator al;
};

#endif //MH_LIB_MAP_HPP
