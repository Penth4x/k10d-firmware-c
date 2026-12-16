/* Self-contained declarations for the restored runtime TU set
 * (gnu-compat/runtime/): funcs.h's lib911 macros (3583ef12) replace these very
 * function names with libc-call macros, so funcs.h must NOT be included in a
 * runtime TU. This header supplies the minimal type/extern surface the 35
 * bodies reference (plus the globals.h data symbols the 6 cross-referencing
 * files use), so the bodies compile as plain functions.
 * Applied via Makefile.gnu -include; GNU-lane only.
 */
#ifndef K10D_GNU_RUNTIME_DECLS_H
#define K10D_GNU_RUNTIME_DECLS_H

typedef unsigned char   uint8_t_;
typedef unsigned short  uint16_t_;
typedef unsigned int    uint;
typedef unsigned char   byte;
typedef unsigned int    uint32_t_;
typedef unsigned long long uint64_t_;
typedef int             int32_t_;
typedef unsigned long long ulonglong;
typedef long long          longlong;

/* globals.h data symbols referenced by the runtime bodies */
extern unsigned char DAT_106220f1[];   /* escape-char lookup table (sscanf) */
extern byte          DAT_10622234;   /* "Inf" ROM string */
extern byte          DAT_10622238;   /* "NaN" ROM string */
extern unsigned int  _DAT_80014a6c;  /* sprintf scratch (format_string_to_buffer) */
extern unsigned int  _DAT_80014a70;  /* sprintf scratch (allocate_buffer_with_status) */

/* in-set prototypes (definition order independent of declaration) */
int   parse_signed_decimal_token(unsigned char *param_1);
int   allocate_buffer_with_status(void *param_1, unsigned int *param_2, int param_3);
int   compare_byte_arrays(void *param_1, void *param_2, int param_3);
void  memcpy_bytes(uint8_t_ *dest, uint8_t_ *src, int count);
void  fill_byte_array(uint8_t_ *buf, uint8_t_ val, int n);
void  copy_string_to_buffer(char *dest, void *src);
int   compare_null_terminated_strings(void *param_1, void *param_2);
void  copy_null_terminated_string(char *dest, char *src);
int   count_string_bytes(char *str);
void  copy_string_with_limit(char *param_1, void *param_2, int param_3);
int   compare_buffer_bytes(const uint8_t_ *buf_a, const uint8_t_ *buf_b, int len);
char *find_common_string_prefix(char *param_1, char *param_2);
void  FUN_1054534e(int param_1, int param_2, int param_3);
uint  compute_modulo_10544c28(uint dividend, uint divisor);
uint  unsigned_divide(uint dividend, uint divisor);
int   format_string_to_buffer_10545140(uint8_t_ *dest_buf, char *fmt, ...);
int   count_lens_fw_update_chars(byte *param_1, byte *param_2, ...);
int   format_value_into_buffer(uint8_t_ *dest_buf, void *param_2, void *param_3, int param_4);
uint32_t_ increment_decimal_string(void *param_1, void *param_2, int param_3, int param_4);
uint32_t_ parse_lens_fw_update_format(void *param_1, void *param_2, void *param_3);
ulonglong parse_float_string_to_fixed(byte *param_1);

/* accurate-named runtime prototypes (see per-file RENAMED notes) */
ulonglong soft_double_add(uint hi_a, uint lo_a, uint hi_b, uint lo_b);
ulonglong soft_double_subtract(uint hi_a, uint lo_a, uint hi_b, uint lo_b);
longlong  soft_double_multiply(uint hi_a, uint lo_a, uint hi_b, uint lo_b);
longlong  soft_double_divide(uint hi_a, uint lo_a, uint hi_b, uint lo_b);
int       soft_double_compare(uint hi_a, void *lo_a, uint hi_b);
int       soft_double_compare4(uint hi_a, uint lo_a, uint hi_b, uint lo_b);
uint64_t_ soft_int_to_double(int s);
uint      soft_float_add(uint a, uint b);
uint      soft_float_subtract(uint a, uint b);
uint      soft_float_multiply(uint a, uint b);
uint      soft_float_divide(uint a, uint b);
ulonglong soft_float_compare(uint a, uint b);
uint      soft_double_to_float(uint hi, uint lo);
int       soft_double_to_int(uint hi, uint lo);
uint64_t_ soft_float_to_double(uint a);
int       soft_float_to_int(uint a);
uint      soft_uint_divide(uint dividend, uint divisor);
uint      soft_uint_modulo(uint dividend, uint divisor);
uint64_t_ soft_uint_to_double(uint u);
int       soft_uint_to_float(uint u);
uint  parse_integer_token(void *param_1, uint param_2, void *param_3);
int   normalize_fixed_point_value_10546d6a(void *param_1);
int   convert_uint_to_hex_string(void *param_1, void *param_2, uint param_3);
int   integer_divide(int param_1, int param_2);
int   compute_modulo_10546d1c(int param_1, int param_2);
#endif
