#ifndef K10D_FATFS_SECTOR_OPS_H
#define K10D_FATFS_SECTOR_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsSectorOps (20 byte-swapped little-endian FAT16/32 sector/cluster I/O helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x1053bf8c..0x1053d2bc.
 */

int loop_transfer_data_chunks(int param_1,uint *param_2,uint param_3,int param_4,uint *param_5);
int write_swapped_word_to_buffer(void *param_1,uint *param_2,uint param_3,uint param_4);
int process_lens_firmware_blocks(void *param_1,uint *param_2);
int run_sequential_subroutine_chain(int param_1,uint *param_2);
uint32_t fetch_and_scan_buffer_segments(int param_1,uint *param_2);
int write_swapped_data_range(void *param_1,uint *param_2,uint param_3,uint param_4,uint param_5);
int fill_buffer_with_byte_swapped_indices(void *param_1,uint *param_2,uint *param_3);
int process_data_block_sequence(void *param_1,uint *param_2,uint param_3,uint *param_4);
int transfer_data_in_chunks_1053cb50(int param_1,void *param_2,uint param_3,int param_4,uint *param_5);
int store_swapped_word_at_offset(void *param_1,uint *param_2,uint param_3,uint param_4);
int process_block_buffer_with_gaps(void *param_1,uint *param_2);
int send_swapped_word_to_device(int param_1,void *param_2);
int allocate_lens_update_buffer_1053d014(void *param_1);
uint32_t release_lens_update_context_1053d0ac(int param_1);
uint32_t dispatch_lens_fw_update_step_1053d0fa(void *param_1,uint *param_2);
int dispatch_lens_fw_update_step_1053d138(void *param_1,uint param_2,uint param_3,uint param_4);
int loop_process_param_blocks(void *param_1,uint param_2);
int dispatch_lens_fw_update_step_1053d1f0(int param_1,void *param_2);
int dispatch_lens_fw_update(int param_1,int param_2,void *param_3);
int dispatch_lens_fw_update_step_1053d2bc(int param_1,uint param_2,int param_3,uint *param_4);

#endif /* K10D_FATFS_SECTOR_OPS_H */