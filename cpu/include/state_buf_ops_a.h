#ifndef K10D_STATE_BUF_OPS_A_H
#define K10D_STATE_BUF_OPS_A_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * StateBufOpsA (57 state/buffer object helpers from 252_, VA 0x104e32f6..0x104e44ae)
 * Consolidated from 252_factory_diagnostic_screen (57 functions).
 * VA range: 0x104e32f6..0x104e44ae.
 */

cls_105bde1c * cls_105bfd6c_new(cls_105bfd6c *param_1);
void cls_105bfd6c_delete(cls_105bfd6c *param_1,uint param_2);
void FUN_104e3364(int param_1,uint32_t param_2);
void cls_105c0074_new(cls_105c0074 *param_1);
void reset_vtable_and_free_if_flagged_104e33c2(void *param_1,uint param_2);
uint32_t return_0_stub_104e33e4(void);
uint32_t return_0_stub_104e33e8(void);
uint32_t parse_and_store_exposure_params(cls_105c1150 *param_1,int param_2);
int get_next_index_from_object(cls_105c1150 *param_1);
void copy_bytes_from_buffer_104e35e2(cls_105c1150 *param_1,int param_2);
void FUN_104e3618(int param_1,uint32_t param_2);
uint32_t call_subroutine_on_field(cls_105c1150 *param_1, uint32_t);
uint32_t FUN_104e3632(int param_1);
uint32_t FUN_104e364c(uint32_t *param_1);
int build_buffer_with_virtual_prefix(cls_105c0074 *param_1,int param_2);
uint32_t build_and_write_param_struct(int param_1,uint16_t *param_2);
uint32_t FUN_104e384c(int param_1,uint32_t param_2);
uint32_t return_0_stub_104e3854(void);
uint32_t FUN_104e3858(int param_1);
uint32_t return_0_stub_104e3872(void);
int toggle_object_flag_bit(int param_1,int param_2);
uint32_t empty_stub_104e3902(uint32_t param_1);
void FUN_104e3904(int param_1,uint32_t param_2);
uint32_t FUN_104e390a(uint32_t *param_1);
int construct_cls_105c03c8_object(uint32_t *param_1);
void init_object_with_vtable_and_flags(void *param_1,uint param_2);
void FUN_104e3996(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
int write_object_id_and_string(int param_1,int param_2);
uint32_t check_virtual_slot_two_match(int param_1,uint32_t param_2,uint param_3);
uint32_t FUN_104e3a34(uint32_t *param_1);
uint32_t process_sensor_readout_request_104e3a44(int *param_1,uint32_t param_2,int param_3,int param_4);
uint32_t return_1_stub_104e3d1a(void);
uint32_t call_helper_with_offset_104e3d26(void *param_1,int param_2);
uint32_t store_result_at_offset_0x1c(int param_1,void *param_2);
int dispatch_three_virtual_ops(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t dispatch_virtual_method_chain_104e3e50(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
int invoke_virtual_and_check_result(uint32_t *param_1,int *param_2);
uint32_t check_node_in_linked_list(void *param_1);
uint32_t allocate_system_heap_block(void *param_1);
void release_heap_block_104e400a(void *param_1);
void allocate_block_from_pool_zero_104e402c(void *param_1);
void free_heap_block(void *param_1);
uint32_t empty_stub_104e406e(uint32_t param_1);
uint32_t empty_stub_104e4070(uint32_t param_1);
uint32_t select_mode_flag_by_param(void *param_1,int param_2);
int parse_structured_data_block(int param_1,uint32_t param_2);
uint32_t return_0_stub_104e42c2(void);
uint16_t swap_two_bytes_if_needed(uint32_t param_1,uint8_t *param_2,int param_3);
uint convert_four_bytes_to_uint(uint32_t param_1,byte *param_2,int param_3);
bool check_tiff_header_magic(uint32_t param_1,short *param_2);
void free_object_if_flag_set_104e434c(uint32_t *param_1,uint param_2);
void free_object_if_flag_set_104e436c(uint32_t *param_1,uint param_2);
void call_helper_if_flag_set_104e438c(int param_1,uint param_2);
uint32_t * allocate_and_zero_struct_104e43a4(uint32_t *param_1);
void FUN_104e4422(int param_1,uint32_t param_2,uint32_t param_3);
int advance_pairwise_buffer_pointers(int *param_1);
int advance_buffer_read_pointer_104e44ae(int param_1);
uint swap_bytes_if_flag_set(uint32_t param_1,uint param_2,int param_3);

#endif /* K10D_STATE_BUF_OPS_A_H */
