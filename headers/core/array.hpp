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

    ~DynArr() {
        al.dealloc(this->data);
    }

    void append(T val) {
        if (this->len == this->cap) {
            grow();
        }
        this->data[this->len] = val;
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
        if (this->len == this->cap) {
            grow();
        }
        if (index > this->len) {
            return;
        }
        TmpBuf<T> buf(this->len - index, this->al);
        memcpy(buf.data, &this->data[index], sizeof(T) * (this->len - index));
        this->data[index] = val;
        memcpy(&this->data[index + 1], buf.data, sizeof(T) * (this->len - index));
        this->len++;
    }

    void insert(T *arr, u32 len, u32 index);
    void remove_ordered(u32 index);
    void remove_unorderd(u32 index);
    T &operator[](i32 index);

private:
    T *data;
    u32 cap;
    Allocator al;
    void grow() {
        this->cap <<= 1;
        this->data = this->al.resize(this->data, this->cap);
    }
};

#endif//MH_ARRAY_HPP
