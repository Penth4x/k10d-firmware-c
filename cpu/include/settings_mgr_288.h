/* Target #208 Phase B: SettingsMgr288 (cpu/src/settings/settings_mgr_288.c) declarations.
 * 43 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_MGR_288_H
#define K10D_SETTINGS_MGR_288_H

#include "frv_intrinsics.h"

#include "structs.h"

void resample_histogram_to_bars_1052c3a4(void *param_1,int *param_2,uint param_3,uint32_t param_4,uint8_t *param_5,
                 ushort param_6,ushort param_7);
uint32_t get_or_init_sram_buffer_1052c5b8(void);
void initialize_object_with_pointers(uint32_t *obj);
void free_heap_if_flag_set_1052c7d4(int param_1,uint param_2);
cls_105b7ee0 * cls_105fa6ac_new(cls_105fa6ac *param_1);
void cls_105fa6ac_delete(cls_105fa6ac *param_1,uint param_2);
void release_child_object_slot_1052c8cc(cls_105fa6ac *param_1);
void init_buffer_and_dispatch_event_1052c8fa(cls_105fa6ac *param_1,uint32_t param_2,uint32_t param_3,int param_4,
                 int param_5);
uint32_t invoke_virtual_slot_10_and_map_result(void *param_1);
void set_field_at_offset_c(void *param_1,int param_2,uint32_t param_3);
cls_105b7ee0 * cls_105fa6d4_new(cls_105fa6d4 *param_1);
void cls_105fa6d4_delete(cls_105fa6d4 *param_1,uint param_2);
uint32_t invoke_virtual_slot_13_1052ca38(cls_105fa6d4 *param_1);
cls_105b7ee0 * cls_105fa6fc_new(cls_105fa6fc *param_1);
void cls_105fa6fc_delete(cls_105fa6fc *param_1,uint param_2);
void reset_two_object_fields(cls_105fa6fc *param_1);
void invoke_virtual_slot_5_and_2(cls_105fa6fc *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
int dispatch_state_machine_step(cls_105fa6fc *param_1,int param_2);
int construct_0x254_byte_object(void *param_1);
void destroy_object_and_free_heap_1052cda2(void *param_1,uint param_2);
void allocate_and_link_heap_blocks(void *param_1);
void release_object_resources_1052cfd2(int param_1);
void copy_status_flags_to_buffer(int param_1);
void call_single_helper_with_two_args_1052d60c(uint32_t *param_1,uint32_t *param_2);
void call_helper_with_offset_arg_1052d62e(int param_1);
void write_byte_to_offset_0x22d(int param_1,uint8_t param_2);
void write_byte_to_offset_0x204(int param_1,uint8_t param_2);
void write_byte_to_offset_0x205(int param_1,uint8_t param_2);
void write_byte_to_offset_0x206(int param_1,uint8_t param_2);
void write_byte_to_offset_0x207(int param_1,uint8_t param_2);
void write_byte_to_offset_0x208(int param_1,uint8_t param_2);
void write_byte_to_offset_0x209(int param_1,uint8_t param_2);
void write_byte_to_offset_0x20a(int param_1,uint8_t param_2);
void set_byte_at_offset_0x20b(int param_1,uint8_t param_2);
void empty_stub_1052c5ea(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
uint32_t empty_stub_1052d61a(uint32_t param_1);
int FUN_1052d61c(int param_1);
uint32_t FUN_1052d626(int param_1);
uint8_t FUN_1052d6a0(int param_1);
uint8_t FUN_1052d6a8(int param_1);
uint32_t FUN_1052c97a(int param_1,uint32_t param_2);
uint32_t empty_stub_1052ca36(uint32_t param_1);
uint32_t FUN_1052ca58(uint32_t param_1,uint32_t param_2);

#endif /* K10D_SETTINGS_MGR_288_H */
