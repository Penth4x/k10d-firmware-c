#ifndef K10D_EVENT_NODE_OPS_A_H
#define K10D_EVENT_NODE_OPS_A_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * EventNodeOpsA (52 event/node state helpers from 253_, VA 0x104e604a..0x104e6842)
 * Consolidated from 253_factory_screen_manager (52 functions).
 * VA range: 0x104e604a..0x104e6842.
 */

void process_pending_event_list(void *param_1,int param_2,uint param_3,int param_4);
void invoke_virtual_slot_14_104e612e(void *param_1,int param_2);
void invoke_virtual_slot_14_104e6148(void *param_1,void *param_2);
uint32_t empty_stub_104e6162(uint32_t param_1);
uint32_t empty_noop_stub_104e6164(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2);
void free_object_if_flag_set_104e6166(uint32_t *param_1,uint param_2);
void FUN_104e6186(int param_1,uint32_t param_2);
int construct_cls_105c0d78_object(uint32_t *param_1);
void init_object_with_vtable_and_flag(void *param_1,uint param_2);
uint32_t FUN_104e61f4(int param_1,uint param_2,int param_3);
uint32_t FUN_104e620a(int param_1, int param_2, int param_3, int param_4);
uint32_t FUN_104e6226(uint32_t *param_1);
uint32_t return_0_stub_104e622a(void);
uint32_t allocate_heap_block_104e622e(void *param_1);
void release_heap_block_104e624e(void *param_1);
void allocate_block_from_pool_zero_104e6270(void *param_1);
void free_heap_block_if_valid(void *param_1);
void FUN_104e62b2(int param_1,int param_2);
uint32_t empty_stub_104e62c4(uint32_t param_1);
void alloc_or_zero_two_words(uint32_t *param_1);
uint copy_and_clamp_byte_value(uint32_t *param_1,uint32_t *param_2);
uint32_t append_char_to_buffer(int *param_1,char *param_2);
void FUN_104e6350(uint32_t *param_1,uint32_t param_2,uint8_t param_3);
uint32_t alloc_system_heap_block(void *param_1);
void release_heap_block_104e6378(void *param_1);
void allocate_block_from_pool_zero_104e639a(void *param_1);
void release_heap_block_if_valid(void *param_1);
void init_or_alloc_zeroed_block(uint32_t *param_1);
void FUN_104e6404(int param_1,uint32_t param_2);
uint32_t FUN_104e640a(uint32_t *param_1);
uint32_t return_0_stub_104e640e(void);
int cls_105c1150_new(cls_105c1150 *param_1);
void cls_105c1150_delete(cls_105c1150 *param_1,uint param_2);
void copy_string_to_struct_offset(int param_1,char *param_2);
uint32_t FUN_104e64d0(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t FUN_104e64ea(int param_1,int param_2,int param_3);
uint32_t FUN_104e652e(int param_1,uint32_t *param_2,uint32_t *param_3);
uint32_t allocate_buffer_from_descriptor_104e653e(int param_1,int param_2);
bool invoke_callback_if_param2_nonzero(int param_1,int param_2);
uint32_t FUN_104e65cc(uint32_t param_1,uint8_t *param_2);
cls_105a1838 * cls_105c11c8_new(cls_105c11c8 *param_1);
void cls_105c11c8_delete(cls_105c11c8 *param_1,uint param_2);
uint32_t copy_nine_words_to_object_104e6668(cls_105c11c8 *param_1,uint32_t *param_2);
uint32_t return_1_stub_104e66b2(void);
uint32_t empty_stub_104e66b6(uint32_t param_1);
uint32_t FUN_104e66b8(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t FUN_104e6710(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t FUN_104e6766(int param_1);
uint32_t FUN_104e679c(int param_1);
bool FUN_104e67d2(int param_1);
cls_105a1838 * cls_105c1218_new(cls_105c1218 *param_1);
void cls_105c1218_delete(cls_105c1218 *param_1,uint param_2);

#endif /* K10D_EVENT_NODE_OPS_A_H */
