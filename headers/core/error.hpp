#ifndef MY_LIB_ERROR_HPP
#define MY_LIB_ERROR_HPP

void mhlibError(const char *fmt, ...);
void mhlibErrorExit(const char *fmt, ...) __attribute__((__noreturn__));

#endif//MY_LIB_ERROR_HPP
