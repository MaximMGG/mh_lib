#ifndef MH_SLICE_HPP
#define MH_SLICE_HPP

#include "types.hpp"

template <typename T> class Slice {
    T *data;
    u32 len;
    Slice(T *data_ptr, u32 from, u32 to) {
        if (to <= from) {
            LIB_ERROR("%s to(%d) <= from(%d)", __FUNCTION__, to, from);
            return;
        }
        this->data = &data_ptr[from];
        this->len = to - from;
    }
    Slice(T *data_ptr, u32 len) : data(data_ptr), len(len) {}
    ~Slice() {}

    Slice clone() {

    }
};


#endif //MH_SLICE_HPP
