#ifndef K10D_EVENT_NODE_OPS_B_H
#define K10D_EVENT_NODE_OPS_B_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * EventNodeOpsB (51 event/node state helpers from 253_, VA 0x104e687a..0x104e80f0)
 * Consolidated from 253_factory_screen_manager (51 functions).
 * VA range: 0x104e687a..0x104e80f0.
 */

uint32_t copy_nine_words_to_object_104e687a(cls_105c1218 *param_1,uint32_t *param_2);
uint32_t return_1_stub_104e68c4(void);
uint32_t empty_stub_104e68c8(uint32_t param_1);
uint32_t FUN_104e68ca(int param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint32_t sd_dma_start(cls_105c1218 *param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint32_t check_object_state_flags_104e6974(cls_105c1218 *param_1);
uint32_t FUN_104e69d2(int param_1);
bool FUN_104e6a08(int param_1);
int process_sensor_readout_request_104e6a1c(uint32_t param_1,uint param_2);
uint32_t check_flag_and_dispatch_104e6dd0(void *param_1,void *param_2,int param_3);
int cls_105c1268_new(cls_105c1268 *param_1);
void cls_105c1268_delete(cls_105c1268 *param_1,uint param_2);
uint32_t init_and_dispatch_two_stage(cls_105c1268 *param_1,int *param_2,int param_3);
uint32_t process_event_sequence_with_callbacks(void *param_1,int *param_2,int param_3);
uint32_t accumulate_value_if_valid(int *param_1,void *param_2,int param_3);
uint32_t call_helper_if_param_nonzero_104e708e(int *param_1,void *param_2,int param_3);
void cls_105c12a0_new(cls_105c12a0 *param_1);
void destructor_cls_105c12a0(uint32_t *param_1,uint param_2);
void free_object_if_flag_set_104e7132(int param_1,uint param_2);
uint32_t * cls_105c1344_new(uint32_t *param_1);
void cls_105c1344_delete(cls_105c1344 *param_1,uint param_2);
uint32_t set_two_word_flags_to_31(cls_105c1344 *param_1);
uint32_t return_constant_one_104e7258(void);
uint32_t empty_stub_104e725c(uint32_t param_1);
void * app_screen_factory_by_mode(int param_1,int param_2,int param_3);
uint32_t app_screen_create_all(int param_1,int param_2);
void write_field_at_index(void *param_1,int param_2,uint32_t param_3);
void write_field_at_offset_104e747c(void *param_1,int param_2,uint32_t param_3);
uint32_t invoke_three_virtual_methods(uint32_t param_1,int *param_2);
void release_up_to_nine_pointers(int param_1,int param_2,void *param_3);
void init_object_with_hash_and_flag(void *param_1,int param_2);
void init_struct_and_set_flag(int param_1,uint16_t param_2);
void set_flag_and_call_helper_104e7640(int param_1,uint16_t param_2);
void invoke_virtual_slot_23(int param_1, uint32_t param_x1);
void update_three_object_fields(cls_105c136c *param_1,int param_2);
void copy_stack_buffer_to_memory_104e77d6(int param_1,int param_2);
cls_105b49ec * cls_105c136c_new(cls_105c136c *param_1);
void cls_105c136c_delete(cls_105c136c *param_1,uint param_2);
void invoke_virtual_slot_on_three_members_104e7abc(cls_105c136c *param_1,uint32_t param_2);
void invoke_virtual_slot_on_three_members_104e7b12(cls_105c136c *param_1,uint32_t param_2);
void alloc_and_zero_twelve_bytes_104e7e88(uint32_t *param_1);
void free_heap_if_flag_set_104e7eae(int param_1,uint param_2);
uint32_t * cls_105c1610_new(uint32_t *param_1);
void cls_105c1610_delete(cls_105c1610 *param_1,uint param_2);
uint32_t init_object_with_two_ids_104e803e(cls_105c1610 *param_1);
uint32_t return_true_stub_104e807c(void);
uint32_t empty_stub_104e8080(uint32_t param_1);
uint32_t check_id_and_set_flag(cls_105c1610 *param_1,int param_2,int param_3);
uint32_t return_1_stub_104e80e8(void);
uint32_t return_1_stub_104e80ec(void);
uint32_t return_1_stub_104e80f0(void);
int init_struct_and_dispatch(int param_1,void *param_2);

#endif /* K10D_EVENT_NODE_OPS_B_H */
