#ifndef MH_JSON_HPP
#define MH_JSON_HPP
#include <stdlib.h>


#include "../core.hpp"

#define DEFAULT_CAP 8


typedef enum {
  JSON_STRING,
  JSON_NUMBER,
  JSON_ARRAY,
  JSON_OBJECT,
  JSON_BOOLEAN,
  JSON_NULL
} JsonType;

class Json {
public:
    String key;
    union Json_Val {
        String str;
        f64 number;
        bool b;
        Json *obj;
        Json *arr;
        Json_Val() {}
        ~Json_Val() {}
    } val;
    u32 len;
    u32 cap;
    JsonType type;

    Json() = default;
    Json(const char *_key, const char *val) {
        this->type = JSON_STRING;
        if (_key != nullptr) {
            this->key = _key;
        }
        this->val.str = val;
    }

    Json(const char *_key, f64 val) {
        this->type = JSON_NUMBER;
        if (_key != nullptr) {
            this->key = _key;
        }
        this->val.number = val;
    }

    Json(const char *_key, bool val) {
        this->type = JSON_BOOLEAN;
        if (_key != nullptr) {
            this->key = _key;
        }
        this->val.b = val;
    }

    Json(const char *_key, JsonType type) {
        if (_key != nullptr) {
            this->key = _key;
        }
        if (type == JSON_OBJECT) {
            this->cap = DEFAULT_CAP;
            this->type = type;
            this->len = 0;
            this->val.obj = static_cast<Json *>(malloc(sizeof(Json) * this->cap));
        } else if (type == JSON_ARRAY) {
            this->cap = DEFAULT_CAP;
            this->type = type;
            this->len = 0;
            this->val.arr = static_cast<Json *>(malloc(sizeof(Json) * this->cap));
        }
    }

    ~Json() {
        if (this->type == JSON_ARRAY) {
            free(this->val.arr);
        } else if (this->type == JSON_OBJECT) {
            free(this->val.obj);
        }
    }

    void add(Json &val);
    void remove(const char *key);
    Json_Val& operator[](const char *key);


private:
};

#endif
