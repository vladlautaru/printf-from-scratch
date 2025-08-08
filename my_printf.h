#ifndef MY_PRINTF_H
#define MY_PRINTF_H

#define STDOUT_FD 1
#define STDERR_FD 2

#if defined(_WIN64) || defined(__x86_64__)
typedef unsigned long long my_size_t;
#else
typedef unsigned int my_size_t;
#endif

typedef enum {false, true} my_bool;

int my_printf(const char* format, ...);

#endif