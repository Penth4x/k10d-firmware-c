#ifndef K10D_EV_DISPLAY_MAPPING_H
#define K10D_EV_DISPLAY_MAPPING_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * EvDisplayMapping (19 pure flat C AE/Av/EV/Tv exposure table lookup & quantization funcs).
 * Consolidated from cpu/src/128_ev_display_mapping/ (0x1045a8ea..0x1045b3e8).
 * Clears the entire directory. Zero vtables, zero inheritance, zero cpu/gen refs.
 */

uint32_t ev_map_code_to_value(uint32_t unused_first, uint32_t input_code);
uint32_t ev_map_index_to_offset_1045a954(uint32_t unused, int enabled, uint32_t index);
uint     ev_lookup_or_compute_index(uint32_t first_param, uint expected_field_a, uint expected_field_b, uint table_stride_mode, byte max_index);
uint     ev_find_exposure_value_index(uint32_t unused_arg, short ev_num, int ev_den, uint table_mode);
uint8_t  ev_read_byte_from_rodata_table(uint32_t unused, int table_index);
uint     ev_lookup_aperture_value_index(uint32_t aperture_code, uint numerator, int denominator, uint table_id, char direct_return_flag, byte direct_return_value);
uint     ev_map_keycode_to_index(uint32_t unused_first_arg, uint raw_keycode);
uint     ev_compute_complement_of_helper_result(uint32_t arg1, short arg2, int arg3, uint arg4);
uint32_t ev_return_3_stub_1045b05a(void);
uint32_t ev_map_index_to_code_value(uint32_t unused_ctx, uint32_t ev_index);
uint32_t ev_FUN_1045b0aa(uint32_t param_1, uint32_t param_2);
uint32_t ev_map_event_code_to_value(uint32_t unused_event_context, uint32_t event_code);
uint32_t ev_map_mode_code_to_index_1045b126(uint32_t ignored_current_index, uint32_t mode_code);
uint32_t ev_FUN_1045b164(uint32_t param_1, uint32_t param_2);
uint     ev_quantize_exposure_value(uint32_t unused_arg, uint ev_num, uint ev_den, uint ev_mode);
uint32_t ev_FUN_1045b18e(uint32_t param_1, uint32_t param_2);
uint8_t  ev_read_byte_from_table_1045b3a0(uint32_t unused_arg, int byte_index);
uint32_t ev_map_mode_index_to_code_1045b3aa(uint32_t unused_first_arg, uint32_t mode_index, int mode_subindex);
uint32_t ev_map_mode_code_to_index_1045b3e8(uint32_t mode_code, uint32_t mode_code_lo, uint32_t sub_mode_code);

#endif /* K10D_EV_DISPLAY_MAPPING_H */
