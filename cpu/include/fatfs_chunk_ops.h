#ifndef K10D_FATFS_CHUNK_OPS_H
#define K10D_FATFS_CHUNK_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsChunkOps (18 FATFS data chunk/block operation helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x105429e0..0x105441e4.
 */

int write_data_in_blocks(int param_1,int param_2,uint32_t *param_3,int *param_4);
int write_2d_region_with_padding(int param_1,int param_2,int param_3,uint32_t *param_4,int *param_5);
int write_buffered_data_block(int param_1,int param_2,int param_3,void *param_4,int *param_5,char param_6);
int write_data_block_with_offset(void *param_1,int param_2,uint param_3);
int compute_lens_fw_block_offset_10542e98(int param_1,int param_2,int param_3,int param_4,uint param_5,int param_6);
int compute_lens_fw_offset(void *param_1,void *param_2,int *param_3,uint *param_4);
int transfer_buffer_in_chunks_10542f3a(int param_1,uint *param_2,uint32_t *param_3,int *param_4);
int calculate_lens_fw_transfer_bounds(int param_1,int *param_2,uint32_t *param_3,int *param_4);
int iterate_context_blocks(void *param_1,int param_2,int *param_3,int *param_4);
int transfer_buffer_block(void *param_1,uint param_2,uint param_3,uint *param_4,uint *param_5);
int send_data_chunk_with_retry(void *param_1,int param_2,int *param_3,int *param_4,int *param_5,byte param_6);
uint32_t validate_lens_fw_params(int param_1,int param_2);
int validate_and_dispatch_lens_state(uint32_t param_1);
int check_lens_fw_update_ready(uint32_t param_1);
int process_two_object_transfer(uint32_t param_1,uint32_t param_2);
int process_data_with_retry_flag(void *param_1);
void release_lens_update_context_105441b6(void);
uint32_t call_function_at_0x1053e4f4(void);

#endif /* K10D_FATFS_CHUNK_OPS_H */