/* Minimal libc string helpers for the freestanding FR30 build.
   Compiled with -fleading-underscore so _strncpy matches the refs. */
#include <stddef.h>

char *strncpy(char *dst, const char *src, size_t n) {
    size_t i = 0;
    for (; i < n && src[i] != '\0'; i++) dst[i] = src[i];
    for (; i < n; i++) dst[i] = '\0';
    return dst;
}
