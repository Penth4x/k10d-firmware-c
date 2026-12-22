/* Target #197 Phase B: SensorConfigMgr (cpu/src/common/sensor_config_mgr.c) declarations.
 * 28 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SENSOR_CONFIG_MGR_H
#define K10D_SENSOR_CONFIG_MGR_H

#include "frv_intrinsics.h"

#include "structs.h"

bool apply_param_state_to_object(int param_1,uint32_t param_2,uint32_t *param_3);
void call_single_helper_104c0fe8(uint32_t, uint32_t);
void call_single_helper_104c0ff6(uint32_t, uint32_t);
void store_value_at_two_offsets(int param_1,uint32_t param_2);
int poll_until_flag_set(int param_1,int param_2,void *param_3,uint param_4);
int copy_object_state_to_buffer(int param_1,uint16_t *param_2);
void process_two_entry_pairs(int param_1,uint16_t *param_2);
void copy_three_bytes_to_list_entries(int param_1,uint16_t *param_2);
uint scan_short_array_for_nonzero(int param_1,short *param_2);
uint32_t process_three_item_groups(int param_1,void *param_2);
uint32_t toggle_three_entry_flags(int param_1,void *param_2);
bool copy_and_dispatch_param_block(int param_1,uint32_t *param_2);
bool process_event_with_callback_104c1bae(int param_1,uint32_t *param_2);
void copy_four_channel_params(uint32_t param_1,void *param_2,void *param_3);
int compare_two_short_arrays(int param_1,short *param_2,short *param_3);
uint32_t compare_two_structs_by_fields(uint32_t param_1,void *param_2,void *param_3);
void write_two_words_to_struct_104c1ff4(int param_1,uint16_t param_2,uint16_t param_3);
uint32_t poll_and_update_entry_state(int param_1,void *param_2);
int call_helper_then_two_followups(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint16_t *param_4);
uint32_t compare_two_short_pairs_104c2112(int param_1,short *param_2,short *param_3);
uint8_t * init_0x2fc_struct_with_two_objects(uint8_t *param_1);
void delete_object_with_two_members(int param_1,uint param_2);
int copy_struct_fields_to_offset_104c22d4(void *param_1);
int * copy_struct_fields_to_offset_104c2310(int param_1);
void init_56_byte_struct_104c2344(uint32_t *param_1);
void free_heap_if_flag_set_104c239c(int param_1,uint param_2);
cls_105b9400 * cls_105b9400_new(cls_105b9400 *param_1);
void cls_105b9400_delete(cls_105b9400 *param_1,uint param_2);

#endif /* K10D_SENSOR_CONFIG_MGR_H */
