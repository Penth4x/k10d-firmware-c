#ifndef K10D_HOST_FUNCS_H
#define K10D_HOST_FUNCS_H

#include <stdint.h>
#include "frv_intrinsics.h"

/* Minimal host runtime declarations for tested OG K10D modules. */
void *heap_alloc(void *size);
void  heap_free(void *ptr);

/* Soft-float runtime helpers referenced by ev_display_mapping.c (exact funcs.h signatures) */
ulonglong add_two_64_bit_integers(uint param_1, uint param_2, uint param_3, uint param_4);
uint      compare_signed_fixed_point(uint param_1, uint param_2);
uint      compare_version_fields(uint param_1, uint param_2);
uint      compute_float_division(uint param_1, uint param_2);
uint64_t  convert_signed_byte_to_unsigned(uint param_1);
uint      encode_float32_to_fixed_point(uint param_1, uint param_2);
uint      multiply_fixed_point_values_10544412(uint param_1, uint param_2);
longlong  multiply_fixed_point_values_105445a2(uint param_1, uint param_2, uint param_3, uint param_4);
int       normalize_fixed_point_value_105448ac(uint param_1, uint param_2);
uint64_t  build_lens_update_packet_10544cd0(uint param_1, void *param_2);

/* Runtime helpers referenced by runtime_lib_ops.c */
uint64_t  compute_lens_fw_crc32(uint param_1);
int       compute_log2_index(uint param_1);
int       copy_lens_fw_field(int param_1, char *param_2);
void      copy_three_char_field(int param_1, int param_2);
int       format_value_into_buffer(uint8_t *param_1, void *param_2, void *param_3, int param_4);
void     *memcpy_bytes(void *dst, const void *src, uint len);
longlong  multiply_two_floats(uint param_1, uint param_2, uint param_3, uint param_4);
int       transfer_data_via_virtual_method(int param_1, int param_2, uint param_3, int param_4, int *param_5);
uint      unsigned_divide(uint dividend, uint divisor);

#endif /* K10D_HOST_FUNCS_H */
