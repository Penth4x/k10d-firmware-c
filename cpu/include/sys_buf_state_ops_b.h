#ifndef K10D_SYS_BUF_STATE_OPS_B_H
#define K10D_SYS_BUF_STATE_OPS_B_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SysBufStateOpsB (56 system buffer state helpers from 251_, VA 0x104e1578..0x104e32e6)
 * Consolidated from 251_buffer_state_manager (56 functions).
 * VA range: 0x104e1578..0x104e32e6.
 */

void copy_field_and_clear_offset(int param_1);
int cls_105bdba0_new(cls_105bdba0 *param_1);
void cls_105bdba0_delete(cls_105bdba0 *param_1,uint param_2);
uint32_t init_object_state_and_flags(cls_105bdba0 *param_1);
int FUN_104e1622(int param_1,int param_2,int param_3);
int FUN_104e1658(int param_1,int param_2,int param_3);
void extract_two_byte_fields(int param_1,uint8_t *param_2,uint32_t param_3,void *param_4);
void copy_bytes_forward(void *param_1,void *param_2,uint param_3);
int cls_105bde1c_new(cls_105bde1c *param_1);
void cls_105bde1c_delete(cls_105bde1c *param_1,uint param_2);
void call_single_helper_on_object_104e17c8(cls_10621600 *param_1);
void serialize_and_send_object(cls_10621600 *param_1);
void invoke_virtual_slot_5_104e18cc(cls_10621600 *param_1,uint32_t param_2);
uint32_t FUN_104e18ee(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
int cls_105be0a0_new(cls_105be0a0 *param_1);
void cls_105be0a0_delete(cls_105be0a0 *param_1,uint param_2);
uint32_t dispatch_event_with_state_update(cls_105be0a0 *param_1);
void build_three_buffer_struct(uint32_t param_1,uint32_t param_2);
int serialize_variable_length_record(void *param_1);
uint8_t read_byte_from_table_104e1efa(int param_1,int param_2);
uint32_t read_nested_pointer_field(int param_1,int param_2);
int cls_105be3a8_new(cls_105be3a8 *param_1);
void cls_105be3a8_delete(cls_105be3a8 *param_1,uint param_2);
uint32_t dispatch_virtual_method_by_id(cls_105be3a8 *param_1);
int cls_105be63c_new(cls_105be63c *param_1);
void cls_105be63c_delete(cls_105be63c *param_1,uint param_2);
uint32_t process_event_and_update_state_104e2142(cls_105be63c *param_1);
int cls_105be9a0_new(cls_105be9a0 *param_1);
void cls_105be9a0_delete(cls_105be9a0 *param_1,uint param_2);
uint32_t allocate_and_fill_buffer_104e2276(cls_105be9a0 *param_1);
int cls_105bec34_new(cls_105bec34 *param_1);
void cls_105bec34_delete(cls_105bec34 *param_1,uint param_2);
uint32_t dispatch_virtual_call_on_success(cls_105bec34 *param_1);
int set_field_and_call_helper_104e25fc(int param_1,uint32_t param_2);
int serialize_struct_to_buffer(int param_1);
int cls_105befcc_new(cls_105befcc *param_1);
void cls_105befcc_delete(cls_105befcc *param_1,uint param_2);
uint32_t compute_and_store_readout_params(cls_105befcc *param_1);
int cls_105bf240_new(cls_105bf240 *param_1);
void cls_105bf240_delete(cls_105bf240 *param_1,uint param_2);
uint32_t init_object_with_two_ids_104e2c9e(cls_105bf240 *param_1,uint32_t param_2,int param_3);
int cls_105bf53c_new(cls_105bf53c *param_1);
void cls_105bf53c_delete(cls_105bf53c *param_1,uint param_2);
uint32_t init_object_with_two_ids_104e2dc6(cls_105bf53c *param_1);
void write_struct_fields_to_target_104e2e9a(int param_1);
uint32_t collect_exposure_settings(void);
int cls_105bf838_new(cls_105bf838 *param_1);
void cls_105bf838_delete(cls_105bf838 *param_1,uint param_2);
uint32_t dispatch_object_operation(cls_105bf838 *param_1);
uint32_t * alloc_and_zero_struct_104e3164(uint32_t *param_1);
void lookup_table_entry_by_index_104e31de(int param_1,uint param_2,int *param_3,uint32_t *param_4);
uint32_t FUN_104e3268(int param_1,uint param_2);
uint32_t FUN_104e3288(int param_1,uint param_2,int param_3);
uint32_t FUN_104e32b0(int param_1,uint param_2,int param_3);
bool FUN_104e32d6(int param_1,int param_2);
bool FUN_104e32e6(int param_1,int param_2);

#endif /* K10D_SYS_BUF_STATE_OPS_B_H */
