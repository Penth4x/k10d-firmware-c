#ifndef K10D_RUNTIME_LIB_OPS_H
#define K10D_RUNTIME_LIB_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * RuntimeLibOps (19 flat C runtime helpers: math, parsing, string, memory, decoding, checksum, lookup).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 */

int rt_abs_int(int param_1);
uint64_t rt_itod(uint param_1);
int rt_integer_divide(int param_1,int param_2);
uint rt_negate_signed_integer(uint param_1);
double rt_log10_10544eca(double x);
uint rt_log2_of_power_of_two(uint param_1);
int rt_compute_modulo_10546d1c(int param_1,int param_2);
int rt_normalize_fixed_point_value_10546d6a(uint *param_1);
ulonglong rt_parse_float_string_to_fixed(byte *param_1);
uint rt_parse_integer_token(uint32_t *param_1,uint param_2,uint *param_3);
int rt_convert_uint_to_hex_string(char *param_1,uint *param_2,uint param_3);
uint32_t rt_validate_ascii_char(int param_1);
void rt_append_dot_to_buffer(void *param_1,void *param_2);
int rt_format_string_to_buffer_1054542a(uint8_t *param_1,char *param_2,void *param_3);
void rt_copy_bytes_forward_or_backward(int param_1,int param_2,int param_3);
int rt_decode_length_prefixed_byte_stream(byte *param_1,byte *param_2);
uint32_t rt_decode_packed_nibble_value(int param_1,void *param_2,uint param_3,uint *param_4);
uint rt_compute_byte_checksum(byte *param_1);
int rt_compute_indexed_lookup_value(int param_1,int param_2,int *param_3,uint *param_4);

#endif /* K10D_RUNTIME_LIB_OPS_H */