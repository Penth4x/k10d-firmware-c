#ifndef _K10D_SETJMP_H
#define _K10D_SETJMP_H
#include <stdint.h>
typedef uint32_t jmp_buf[10];
int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val) __attribute__((noreturn));
#endif
