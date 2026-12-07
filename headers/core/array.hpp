#ifndef MH_ARRAY_HPP
#define MH_ARRAY_HPP
#include "types.hpp"
#include "mem.hpp"
#include <string.h>

#define DEFAULT_DYN_ARR_CAP 32


template <typename T>
class DynArr {
public:
    u32 len = 0;
    DynArr(Allocator al = heap) {
        this->al = al;
        this->cap = DEFAULT_DYN_ARR_CAP;
        this->data = al.make_many<T>(this->cap);
    }

    DynArr(u32 size, Allocator al = heap) {
        this->al = al;
        this->cap = size;
        this->data = al.make_many<T>(this->cap);
    }

    DynArr(T *arr, u32 size, Allocator al = heap) {
        this->al = al;
        if (size > DEFAULT_DYN_ARR_CAP) {
            this->cap = (size % DEFAULT_DYN_ARR_CAP) > 0 ? ((size / DEFAULT_DYN_ARR_CAP) + 1) * size : size;
        } else {
            this->cap = DEFAULT_DYN_ARR_CAP;
        }
        this->data = al.make_many<T>(this->cap);
        memcpy(this->data, arr, sizeof(T) * size);
        this->len = size;
    }

    DynArr(DynArr &&other) noexcept {
      this->data = other.data;
      this->cap = other.cap;
      this->len = other.len;
      this->al = other.al;

      other.data = nullptr;
      other.cap = 0;
      other.len = 0;

    }

    DynArr& operator=(DynArr &&other) noexcept {
      if (this == &other) {return *this;}

      if (this->data != nullptr) {
        al.dealloc(this->data);
      }

      this->data = other.data;
      this->len = other.len;
      this->cap = other.cap;
      this->al = other.al;

      other.data = nullptr;
      other.len = 0;
      other.cap = 0;

      return *this;
    }

    ~DynArr() {
      for(u32 i = 0; i < this->len; i++) {
        this->data[i].~T();
      }
      al.dealloc(this->data);
    }

    void append(T& val) {
        if (this->len == this->cap) {
            grow();
        }
        new (&this->data[this->len]) T(val);
        this->len++;
    }

    void append(T&& val) {
        if (this->len == this->cap) {
            grow();
        }

        new (&this->data[this->len]) T(move(val));
        this->len++;
    }

    void append(T *arr, u32 len) {
        while(len > (this->cap - this->len)) {
            grow();
        }
        memcpy(&this->data[this->len], arr, sizeof(T) * len);
        this->len += len;
    }

    void insert(T val, u32 index) {
        if (index > this->len) {
            return;
        }
        if (this->len == this->cap) {
            grow();
        }
        TmpBuf<T> buf(this->len - index, this->al);
        memcpy(buf.data, &this->data[index], sizeof(T) * (this->len - index));
        this->data[index] = val;
        memcpy(&this->data[index + 1], buf.data, sizeof(T) * (this->len - index));
        this->len++;
    }

    void insert(T *arr, u32 len, u32 index) {
        if (index > this->len) {return;}
        while(len > (this->cap - this->len)) {grow();}
        TmpBuf<T> buf(this->len - index, this->al);
        memcpy(buf.data, &this->data[index], sizeof(T) * (this->len - index));
        memcpy(&this->data[index], arr, sizeof(T) * len);
        memcpy(&this->data[index + len], buf.data, sizeof(T) * (this->len - index));
        this->len += len;
    }

    void remove_ordered(u32 index) {
        if (index >= this->len) {return;}
        TmpBuf<T> buf(this->len - index - 1, this->al);
        memmove(&this->data[index], &this->data[index + 1], sizeof(T) * (this->len - index - 1));
        // memcpy(buf.data, &this->data[index + 1], sizeof(T) * (this->len - index - 1));
        // memcpy(&this->data[index], buf.data, sizeof(T) * (this->len - index - 1));
        this->len--;
    }

    void remove_unorderd(u32 index) {
        if (index >= this->len) {return;}
        this->data[index] = this->data[this->len - 1];
        this->len--;
    }

    T &operator[](i32 index) {
        if ((index < 0) || (index >= this->len)) {
            mhlibErrorExit("%s index out of bounds, arr len: %d, index: %d", __FUNCTION__, this->len, index);
        }
        return this->data[index];
    }

private:
    T *data;
    u32 cap;
    Allocator al;
    void grow() {
        this->cap <<= 1;
        this->data = cast<T *>(this->al.resize(this->data, sizeof(T) * this->cap));
    }
};

#endif//MH_ARRAY_HPP
