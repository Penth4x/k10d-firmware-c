#ifndef K10D_NOR_FLASH_OPS_H
#define K10D_NOR_FLASH_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * NorFlashOps (20 flat NOR flash block/sector read/write/verify functions).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1044419e..0x10444776).
 * AMD x16 command set, run from RAM at 0x800004xx. 8 KiB boot sectors per table 0x105a0f88.
 */

uint32_t nor_flash_copy_buffer_with_length_check(uint32_t param_1, int param_2, int param_3, uint param_4);
uint32_t nor_flash_copy_buffer_with_clamped_length(uint32_t param_1, int param_2, int param_3, uint param_4);
uint32_t nor_flash_copy_buffer_segment(uint32_t param_1, char *param_2, int param_3, uint param_4);
uint32_t nor_flash_program_block(uint32_t param_1, char *param_2, int param_3, uint param_4);
uint32_t nor_flash_dispatch_two_param_helper(uint32_t param_1, int param_2);
uint32_t nor_flash_dispatch_three_stage_operation(uint32_t param_1, int param_2);
uint32_t nor_flash_dispatch_param_based_on_check(uint32_t param_1, char *param_2);
uint32_t nor_flash_dispatch_param_with_fallback(uint32_t param_1, char *param_2);
uint32_t nor_flash_copy_words_to_buffer(uint32_t param_1, char *param_2, int param_3, uint param_4);
void     nor_flash_copy_halfwords_to_stack(uint32_t param_1, int param_2, int param_3);
int      nor_flash_retry_program_on_error(uint32_t param_1, uint32_t param_2, uint32_t param_3);
uint32_t nor_flash_compare_short_arrays(uint32_t param_1, int param_2, int param_3, uint param_4);
int      nor_flash_classify_value_against_threshold_table(uint32_t param_1, uint param_2);
uint32_t nor_flash_lookup_table_entry_by_index_104446dc(uint32_t param_1, int param_2);
uint32_t nor_flash_call_two_helpers_in_sequence_104446fc(uint32_t param_1, uint r5_in);
int      nor_flash_compute_half_distance_from_base(uint32_t param_1, void *param_2);
uint32_t nor_flash_lookup_table_entry_by_index_10444730(uint32_t param_1, int param_2);
uint32_t nor_flash_call_two_helpers_in_sequence_10444750(uint32_t param_1, uint r5_in);
uint32_t nor_flash_validate_index_range(uint32_t param_1, int param_2);
uint32_t nor_flash_check_sram_address_range(uint32_t param_1, char *param_2);

#endif /* K10D_NOR_FLASH_OPS_H */
