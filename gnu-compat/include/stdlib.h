/* Minimal declarations for the GNU build (Makefile.gnu): funcs.h's lib911 cast
 * macros (3583ef12) call atoi/strtol by C name. Declarations only -- the
 * freestanding build resolves the symbols to lib911 thunks (lib911_thunks.s)
 * jumping to the stock library addresses, the same code the fcc candidate runs.
 */
#ifndef K10D_GNU_STDLIB_H
#define K10D_GNU_STDLIB_H
int atoi(const char *);
long strtol(const char *, char **, int);
#endif
