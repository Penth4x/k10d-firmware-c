/* Minimal FR30 libgcc runtime helpers (stand-in for libgcc.a which this
   GCC mirror build doesn't produce). Compiled with -fleading-underscore so
   symbols come out as ___divsi3 etc. (matching the triple-underscore refs
   GCC emits for 32-bit int div/mod on FR30). */

int __divsi3(int a, int b) { return a / b; }
int __modsi3(int a, int b) { return a % b; }
unsigned int __udivsi3(unsigned int a, unsigned int b) { return a / b; }
unsigned int __umodsi3(unsigned int a, unsigned int b) { return a % b; }

/* FR-V register clear — no-op on FR30 (the decompiler emitted it for a
   register-bank clear that has no FR30 equivalent). */
void __frv_reg_unset(void) { }
