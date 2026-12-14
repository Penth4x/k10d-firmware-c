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
	return parse_signed_decimal_token((unsigned char *)s);
}

long strtol(const char *s, char **endp, int base)
{
	return (long)allocate_buffer_with_status((void *)s, (unsigned int *)endp, base);
}

int memcmp(const void *a, const void *b, size_t n)
{
	/* d341: inline loop, same realignment as memset/memcpy. */
	const uint8_t_ *pa = (const uint8_t_ *)a;
	const uint8_t_ *pb = (const uint8_t_ *)b;
	while (n--) {
		if (*pa != *pb) return (int)*pa - (int)*pb;
		pa++; pb++;
	}
	return 0;
}

void *memset(void *d, int v, size_t n)
{
	/* d341: inline the fill loop directly. The wrapper->fill_byte_array
	 * call level added one CALL record per memset where stock emits one,
	 * shifting t1's call-stream alignment (gate t1#3512 class). Byte loop
	 * matches the decompiled body's semantics exactly. */
	uint8_t_ *p = (uint8_t_ *)d;
	uint8_t_ b = (uint8_t_)v;
	while (n--) *p++ = b;
	return (void *)d;
}

void *memcpy(void *d, const void *s, size_t n)
{
	/* d341: same realignment as memset -- inline, no wrapper call level. */
	uint8_t_ *dp = (uint8_t_ *)d;
	const uint8_t_ *sp = (const uint8_t_ *)s;
	while (n--) *dp++ = *sp++;
	return (void *)d;
}

char *strcat(char *d, const char *s)
{
	copy_string_to_buffer(d, (void *)s);
	return d;
}

int strcmp(const char *a, const char *b)
{
	return compare_null_terminated_strings((void *)a, (void *)b);
}

char *strcpy(char *d, const char *s)
{
	copy_null_terminated_string(d, (char *)s);
	return d;
}

size_t strlen(const char *s)
{
	return (size_t)count_string_bytes((char *)s);
}

char *strncat(char *d, const char *s, size_t n)
{
	copy_string_with_limit(d, (void *)s, (int)n);
	return d;
}

int strncmp(const char *a, const char *b, size_t n)
{
	return compare_buffer_bytes((const uint8_t_ *)a, (const uint8_t_ *)b, (int)n);
}

char *strstr(const char *haystack, const char *needle)
{
	return find_common_string_prefix((char *)haystack, (char *)needle);
}
