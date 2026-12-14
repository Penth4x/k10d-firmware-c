/* C-name shims for the GNU build (Makefile.gnu): funcs.h's lib911 cast macros
 * (commit 3583ef12) call libc names -- atoi, memcmp, memcpy, memset, strcat,
 * strcmp, strcpy, strlen, strncat, strncmp, strstr, strtol. The implementations
 * are the restored decompiled stock bodies in gnu-compat/runtime/ (3583ef12
 * removed them from cpu/src when it linked Softune's lib911 into the fcc
 * build): the same code, decompiled. GNU-lane only -- the fcc build never
 * sees this file, and no stock bytes are executed at stock addresses.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int atoi(const char *s)
{
	return parse_signed_decimal_token((unsigned char *)s);
}

long strtol(const char *s, char **endp, int base)
{
	return (long)allocate_buffer_with_status((void *)s, (uint32_t *)endp, base);
}

int memcmp(const void *a, const void *b, size_t n)
{
	return compare_byte_arrays((void *)a, (void *)b, (int)n);
}

void *memcpy(void *d, const void *s, size_t n)
{
	memcpy_bytes((uint8_t *)d, (uint8_t *)s, (int)n);
	return (void *)d;
}

void *memset(void *d, int v, size_t n)
{
	fill_byte_array((uint8_t *)d, (uint8_t)v, (int)n);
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
	return compare_buffer_bytes((const uint8_t *)a, (const uint8_t *)b, (int)n);
}

char *strstr(const char *haystack, const char *needle)
{
	return find_common_string_prefix((char *)haystack, (char *)needle);
}
