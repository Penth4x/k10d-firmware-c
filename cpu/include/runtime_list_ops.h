#ifndef K10D_RUNTIME_LIST_OPS_H
#define K10D_RUNTIME_LIST_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * RuntimeListOps (18 C-runtime buffer-pool/linked-list helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x10546086..0x10547218.
 */

uint32_t parse_lens_fw_update_format(void *param_1_p,void *param_2_p,void *param_3_p);
uint32_t check_value_in_range_list(uint param_1,byte *param_2,byte *param_3);
void dispatch_lens_update_callback(int param_1,int param_2,code *param_3,int param_4);
int alloc_and_init_lens_fw_buffer(int buf_addr,int entry_count,int entry_stride,vec_ctor_fn init_fn,code *alloc_fn,int use_custom_alloc);
int forward_six_args_to_helper_10546f88(int param_1, int param_2, void *param_3, uint32_t param_4, void *param_5);
void call_lens_update_helper_10546fa8(int param_1,int param_2,int param_3,void *param_4);
int get_lens_fw_update_status(void *buf,int entry_count,int entry_stride,vec_ctor_fn init_fn);
void iterate_lens_fw_blocks(int param_1,int param_2,int param_3,code *param_4,int param_5,uint32_t param_6,uint32_t param_7);
void lens_fw_update_teardown(int r4_in,int r5_in,int r6_in,void *r7_in,int param_5);
void call_lens_update_helper_1054705e(int param_1,int param_2,int param_3,void *param_4,uint32_t param_5,uint32_t param_6);
void initialize_lens_update_object(void *buf, int byte_count);
void call_lens_update_helper_10547090(void);
void process_pending_update_queue(void);
void prepend_to_singly_linked_list(uint32_t *new_node);
void call_two_unnamed_helpers_105470e8(void);
void iterate_lens_fw_update_entries(void);
uint32_t poll_transfer_state(int *param_1);
void insert_into_sorted_block_list(int *param_1,int *param_2);

#endif /* K10D_RUNTIME_LIST_OPS_H */