/* Target #208 Phase B: SettingsHandleMgr (cpu/src/settings/settings_handle_mgr.c) declarations.
 * 32 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_HANDLE_MGR_H
#define K10D_SETTINGS_HANDLE_MGR_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t check_magic_word_pair(int *magic_block);
void write_fill_pattern_word_105208c6(uint32_t *param_1,int param_2);
void write_magic_to_offset_0x104(int param_1,int param_2);
void copy_64_bytes_from_words(int param_1,int param_2);
uint32_t expand_bytes_to_words(int param_1,int param_2);
cls_105ab830 * cls_105d7168_new(cls_105d7168 *this);
void cls_105d7168_delete(cls_105d7168 *param_1,uint param_2);
void call_helper_with_0x10005000(void);
void copy_64_words_from_rom(void);
void call_two_helpers_with_fixed_args(void);
void call_single_sdr_address_10520b22(uint32_t, uint32_t);
void call_single_sdram_address_10520b36(uint32_t, uint32_t);
cls_105b3d34 * cls_105d71e4_new(cls_105d71e4 *param_1);
void cls_105d71e4_delete(cls_105d71e4 *param_1,uint param_2);
void issue_sequential_config_commands(cls_105d71e4 *param_1);
cls_105b3d34 * cls_105d722c_new(cls_105d722c *param_1);
void cls_105d722c_delete(cls_105d722c *param_1,uint param_2);
void fill_and_configure_object_regions(cls_105d722c *param_1);
int * alloc_dynamic_array_header(int *param_1,int param_2);
void free_object_if_flag_set_1052107a(void *param_1,uint param_2);
int init_0x2f4_byte_object(void *param_1);
void init_struct_with_two_buffers(void *param_1);
uint32_t FUN_10520adc(void);
void FUN_105208fa(int param_1,int param_2,int param_3);
int FUN_1052098e(int param_1);
void FUN_10521296(int param_1,int param_2);
void FUN_10520a94(void);
uint32_t FUN_10520ac8(void);
uint32_t FUN_10520ad0(void);
uint32_t return_0x84_stub_10520ad8(void);
void copy_stack_bytes_via_helper(int param_1);
void copy_stack_buffer_via_helper(int param_1);

#endif /* K10D_SETTINGS_HANDLE_MGR_H */
