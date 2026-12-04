#include "../../headers/core/error.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

void mhlibError(const char *fmt, ...) {
  va_list li;
  va_start(li, fmt);
  vfprintf(stderr, fmt, li);
  va_end(li);
}

void mhlibErrorExit(const char *fmt, ...) {
  va_list li;
  va_start(li, fmt);
  vfprintf(stderr, fmt, li);
  va_end(li);
  exit(EXIT_FAILURE);
}
