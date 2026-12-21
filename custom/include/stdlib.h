#ifndef _K10D_STDLIB_H
#define _K10D_STDLIB_H
#include <stddef.h>
long   strtol(const char *nptr, char **endptr, int base);
float  strtof(const char *nptr, char **endptr);
double strtod(const char *nptr, char **endptr);
int    abs(int x);
void  *malloc(size_t n);
void  *realloc(void *p, size_t n);
void   free(void *p);
void   abort(void) __attribute__((noreturn));
void   exit(int code) __attribute__((noreturn));
char  *getenv(const char *name);
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#endif
