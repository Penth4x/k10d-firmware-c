/* C-name shims for the GNU build (Makefile.gnu): funcs.h's lib911 cast macros
 * (commit 3583ef12) call libc names -- atoi, memcmp, memcpy, memset, strcat,
 * strcmp, strcpy, strlen, strncat, strncmp, strstr, strtol. The implementations
 * are the restored decompiled stock bodies in gnu-compat/runtime/ (compiled
 * macro-free via runtime_decls.h): the same code, decompiled.
 *
 * BUG HISTORY (fixed 2026-12-14): this file used to include funcs.h for the
 * prototypes -- but funcs.h DEFINES the 13 lib911 macros, and the macro fires
 * INSIDE these wrapper bodies: strlen's call to count_string_bytes expanded
 * to a call to strlen itself. GCC tail-called the self-call into a single
 * `bra _strlen` (objdump receipt: strlen/strncmp/strstr = branch-to-self,
 * PC frozen on one instruction for 4.5M insns, zero memory effects; the
 * GNU boot wedged exactly there at ic=536784, t0's "PENTAX" strlen).
 *
 * The fix: include ONLY runtime_decls.h -- macro-free, declares every
 * tree-name prototype the wrappers need. The wrappers then call the real
 * runtime bodies; the macro cycle is broken. GNU-lane only.
 */
#include "runtime_decls.h"
#include <stddef.h>

int atoi(const char *s)
{
	return parse_signed_decimal_token((unsigned char *)(unsigned long)s);
}

long strtol(const char *s, char **endp, int base)
{
	return (long)allocate_buffer_with_status((void *)(unsigned long)s, (unsigned int *)endp, base);
}

int memcmp(const void *a, const void *b, size_t n)
{
	/* Match stock compare_byte_arrays @ 0x10545108: signed int count (<= 0 -> 0). */
	const uint8_t_ *pa = (const uint8_t_ *)a;
	const uint8_t_ *pb = (const uint8_t_ *)b;
	int rem = (int)n;
	while (rem > 0) {
		if (*pa != *pb) return (int)*pa - (int)*pb;
		pa++; pb++;
		rem--;
	}
	return 0;
}

void *memset(void *d, int v, size_t n)
{
	/* Match stock fill_byte_array @ 0x10545132: signed int count (<= 0 -> no-op)
	 * and backwards byte fill from d[n-1] down to d[0]. Forward fill diverged
	 * fatally on stock's own DNG RAW Dev NULL-alloc quirk (0x0c000000 bytes),
	 * wiping FR60 on-chip I/O (0x0000..0x0fff) + IRQ stack (0x875c) -> BADPC 0x0. */
	uint8_t_ *p = (uint8_t_ *)d;
	uint8_t_ b = (uint8_t_)v;
	int i = (int)n;
	while (i > 0) {
		i--;
		p[i] = b;
	}
	return (void *)d;
}

void *memcpy(void *d, const void *s, size_t n)
{
	/* Match stock memcpy_bytes @ 0x10545122: signed int count (<= 0 -> no-op)
	 * and backwards byte copy from [n-1] down to [0] (preserves overlapping
	 * right-shifts where d > s). */
	uint8_t_ *dp = (uint8_t_ *)d;
	const uint8_t_ *sp = (const uint8_t_ *)s;
	int i = (int)n;
	while (i > 0) {
		i--;
		dp[i] = sp[i];
	}
	return (void *)d;
}

char *strcat(char *d, const char *s)
{
	/* stock copy_string_to_buffer: walk d to NUL, copy s incl NUL */
	char *p = d;
	while (*p) p++;
	while ((*p++ = *s++) != '\0') ;
	return d;
}

int strcmp(const char *a, const char *b)
{
	/* stock compare_null_terminated_strings: byte diff, exit on b's NUL */
	for (;; a++, b++) {
		int diff = (int)(uint8_t_)*a - (int)(uint8_t_)*b;
		if (diff) return diff;
		if (!*b) return 0;
	}
}

char *strcpy(char *d, const char *s)
{
	/* stock copy_null_terminated_string: copy incl NUL */
	char *r = d;
	while ((*d++ = *s++) != '\0') ;
	return r;
}

size_t strlen(const char *s)
{
	/* stock count_string_bytes */
	const char *p = s;
	while (*p) p++;
	return (size_t)(p - s);
}

char *strncat(char *d, const char *s, size_t n)
{
	/* stock copy_string_with_limit: walk d to NUL, per-byte budget check,
	 * NUL-terminate on exit (incl. overwriting a copied NUL -- original
	 * writes dst[i]=0 at the last-read index either way) */
	char *p = d;
	int i = 0;
	while (*p) p++;
	for (;;) {
		char c = s[i];
		if ((int)n < 1) break;
		p[i] = c;
		n--;
		if (c == '\0') break;
		i++;
	}
	p[i] = '\0';
	return d;
}

int strncmp(const char *a, const char *b, size_t n)
{
	/* stock compare_buffer_bytes: n-byte compare, NUL-exit on b */
	while ((int)n > 0) {
		int diff = (int)(uint8_t_)*a - (int)(uint8_t_)*b;
		if (diff) return diff;
		if (!*b) return 0;
		a++; b++; n--;
	}
	return 0;
}

char *strstr(const char *haystack, const char *needle)
{
	return find_common_string_prefix((char *)(unsigned long)haystack, (char *)(unsigned long)needle);
}
