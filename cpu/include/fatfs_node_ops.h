#ifndef K10D_FATFS_NODE_OPS_H
#define K10D_FATFS_NODE_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsNodeOps (18 FATFS node operation helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x1053d32c..0x1053df10.
 */

int dispatch_lens_update_step(int param_1,uint param_2,int param_3);
int read_data_into_buffer(int param_1,int param_2);
void insert_lens_fw_block(int param_1,int param_2,uint param_3);
uint32_t merge_lens_fw_block_entry(void *param_1,int *param_2);
int allocate_lens_fw_buffer_1053d612(void *param_1,uint param_2,uint32_t *param_3);
int *split_lens_fw_block(int *param_1,int param_2,uint param_3);
int allocate_lens_fw_segment(void *param_1,uint *param_2,uint param_3,uint param_4,int *param_5);
void merge_overlapping_fw_blocks(void *param_1,uint *param_2);
int write_sequential_data_blocks(int param_1,void *param_2,int *param_3);
int iterate_struct_array_entries(void *param_1,uint *param_2);
int lens_fw_update_step_1053db22(int param_1);
uint32_t FUN_1053db52(int param_1,uint32_t *param_2);
int process_block_range(void *param_1);
uint32_t allocate_lens_update_buffer_1053dc86(void *ctx);
uint32_t release_lens_update_resource(void *ctx);
int write_aligned_data_block(int param_1,int param_2,int param_3,int param_4,uint param_5,int *param_6);
int transfer_buffer_with_alignment(int param_1,int param_2,void *param_3,void *param_4,int param_5,int *param_6);
uint32_t store_value_at_offset_0x70(int param_1,uint32_t param_2);
uint32_t dispatch_by_mode_field_1053dc22(int param_1);

#endif /* K10D_FATFS_NODE_OPS_H */