/* Tree-name aliases for the renamed runtime bodies (per-file RENAMED notes):
 * cpu/src call sites still reference the old model-proposed names; each alias
 * forwards to the accurately-named definition. GNU-lane only.
 */
#include <stdint.h>
#include "runtime_decls.h"
ulonglong compare_64_bit_integers(uint param_1,void *param_2,uint param_3,uint param_4) { return soft_double_subtract(param_1, (uint)(uintptr_t)param_2, param_3, param_4); }
ulonglong add_two_64_bit_integers(uint param_1,void *param_2,uint param_3,uint param_4) { return soft_double_add(param_1, (uint)(uintptr_t)param_2, param_3, param_4); }
uint compare_signed_fixed_point(uint param_1,uint param_2) { return soft_float_subtract(param_1, param_2); }
uint multiply_fixed_point_values_10544412(uint param_1,uint param_2) { return soft_float_add(param_1, param_2); }
int compute_lens_fw_block_offset_10544502(uint param_1,void *param_2,uint param_3) { return soft_double_compare(param_1, param_2, param_3); }
ulonglong pack_lens_fw_update_word(uint param_1,uint param_2) { return soft_float_compare(param_1, param_2); }
longlong multiply_fixed_point_values_105445a2(uint param_1,uint param_2,uint param_3,uint param_4) { return soft_double_divide(param_1, param_2, param_3, param_4); }
uint compare_version_fields(uint param_1,uint param_2) { return soft_float_divide(param_1, param_2); }
uint encode_float32_to_fixed_point(uint param_1,uint param_2) { return soft_double_to_float(param_1, param_2); }
int normalize_fixed_point_value_105448ac(uint param_1,uint param_2) { return soft_double_to_int(param_1, param_2); }
uint64_t_ convert_signed_byte_to_unsigned(uint param_1) { return soft_float_to_double(param_1); }
int count_leading_zeros(uint param_1) { return soft_float_to_int(param_1); }
longlong multiply_two_floats(uint param_1,uint param_2,uint param_3,uint param_4) { return soft_double_multiply(param_1, param_2, param_3, param_4); }
uint compute_float_division(uint param_1,uint param_2) { return soft_float_multiply(param_1, param_2); }
uint unsigned_divide(uint dividend, uint divisor) { return soft_uint_divide(dividend, divisor); }
uint64_t_ compute_lens_fw_crc32(uint param_1) { return soft_uint_to_double(param_1); }
int compute_log2_index(uint param_1) { return soft_uint_to_float(param_1); }
uint compute_modulo_10544c28(uint dividend, uint divisor) { return soft_uint_modulo(dividend, divisor); }
