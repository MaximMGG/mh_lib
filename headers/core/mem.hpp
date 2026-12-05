#ifndef MH_MEM_HPP
#define MH_MEM_HPP
#include <new>

#include "types.hpp"
#include "error.hpp"
#include <stdlib.h>

//void *operator new (u64 count, ptr p) noexcept;

class Allocator {
public:

  ptr alloc(i64 size) {
      ptr p = malloc(size);
      if (p == nullptr) {
          mhlibError("%s malloc error, try to alloc %ld bytes", __FUNCTION__, size);
          return nullptr;
      }
      return p;
  }
  ptr alloc_zero(i64 size) {
      ptr p = malloc(size);
      if (p == nullptr) {
          mhlibError("%s malloc error, try to alloc %ld bytes", __FUNCTION__, size);
          return nullptr;
      }
      memset(p, 0, size);
      return p;
  }
  ptr resize(ptr old, i64 size) {
      ptr new_p = realloc(old, size);
      if (new_p == nullptr) {
          mhlibError("%s realloc error, try to realloc %ld bytes", __FUNCTION__, size);
          return nullptr;
      }
      return new_p;
  }
  void dealloc(ptr p) {
      if (p != nullptr) {
          free(p);
      }
  }
  template <typename T, typename... Args>
  T *make(Args&&... args) {
      ptr p = malloc(sizeof(T));
      //memcpy(p, &tmp, sizeof(T));
      if (p == nullptr) {
          mhlibError("%s malloc error, try to alloc %ld bytes", __FUNCTION__, sizeof(T));
          return nullptr;
      }
      T *res = new(p) T(args...);
      return res;
  }
  template <typename T>
  T *make_many(u32 size) {
      T *p = (T *)malloc(sizeof(T) * size);
      if (p == nullptr) {
          mhlibError("%s malloc error, try to alloc %ld bytes", __FUNCTION__, sizeof(T));
          return nullptr;
      }
      return p;
  }

  template <typename T>
  void destroy(T *t) {
    t->~T();
    dealloc(t);
  }

  Allocator() = default;
  ~Allocator() = default;
};


extern Allocator heap;

typedef enum {
    ARENA_FIXED, ARENA_GROWING
} Arena_Type;
#define ARENA_DEFAULT_PAGE_SIZE 40960

//Need to fix, when count of pages quate high, it started to work slowly the heap allocator
class Arena_Allocator : public Allocator {
public:
    Arena_Allocator(u32 page_size = ARENA_DEFAULT_PAGE_SIZE, Arena_Type type = ARENA_GROWING, Allocator back_allocator = heap) {
        this->pages = heap.make<Arena_Page>();
        this->pages->next = nullptr;
        this->pages->data = cast<byte *>(heap.alloc(page_size));
        this->pages->size = page_size;
        this->pages->offset = 0;
        this->back_allocator = heap;
        this->page_size = page_size;
        this->type = type;
    }

    ~Arena_Allocator() {
        Arena_Page *cur = this->pages;
        while(cur != nullptr) {
            this->back_allocator.dealloc(cur->data);
            Arena_Page *next = cur->next;
            this->back_allocator.dealloc(cur);
            cur = next;
        }
    }

    ptr alloc(i64 size) {
        if (this->type == ARENA_FIXED) {
            if ((this->pages->size - this->pages->offset) < size) {
                return nullptr;
            } else {
                ptr res = &this->pages->data[this->pages->offset];
                this->pages->offset += size;
                return res;
            }
        } else if (this->type == ARENA_GROWING) {
            Arena_Page *page = this->pages;
            while(true) {
                if ((page->size - page->offset) < size) {
                    if (page->next == nullptr) {
                        if (size > this->page_size) {
                            page->next = create_page(size);
                        } else {
                            page->next = create_page(this->page_size);
                        }
                        page = page->next;
                    } else {
                        page = page->next;
                    }
                    continue;
                } else {
                    ptr res = &page->data[page->offset];
                    page->offset += size;
                    return res;
                }
            }
            return nullptr;
        }
        return nullptr;
    }
    ptr alloc_zero(i64 size) {
        ptr p = alloc(size);
        memset(p, 0, size);
        return p;
    }
    ptr resize(ptr old, i64 size) {
        ptr new_p = alloc(size);
        memcpy(new_p, old, size);
        return new_p;
    }
    void dealloc(ptr p) {

    }
    template <typename T, typename... Args>
    T *make(Args&&... args) {
        ptr p = alloc(sizeof(T));
        T *res = new (p) T(args...);
        return res;
    }
    template <typename T>
    T *make_many(u32 size) {
      T *t = cast<T *>(alloc(sizeof(T) * size));
      return t;
    }

    void clean() {
        Arena_Page *cur = this->pages;
        while(cur != nullptr) {
            cur->offset = 0;
            cur = cur->next;
        }
    }

private:
typedef struct Arena_Page {
    byte *data;
    i32 size;
    u32 offset;
    struct Arena_Page *next;
} Arena_Page;
    Arena_Page *pages;
    Allocator back_allocator;
    i64 page_size;
    Arena_Type type;

    Arena_Page *create_page(i64 page_size = ARENA_DEFAULT_PAGE_SIZE) {
        Arena_Page *page = this->back_allocator.make<Arena_Page>();
        page->size = page_size;
        page->data = cast<byte *>(this->back_allocator.alloc(page_size));
        page->offset = 0;
        page->next = nullptr;
        return page;
    }
};

template <typename T>
class TmpBuf {
public:
    T *data;
    u32 len;
    TmpBuf(u32 len, Allocator al = heap) {
        this->data = al.make_many<T>(len);
        this->len = len;
    }
    ~TmpBuf() {
        this->al.dealloc(this->data);
    }
private:
    Allocator al;
};



#endif //
