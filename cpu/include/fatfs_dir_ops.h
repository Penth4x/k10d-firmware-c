#ifndef K10D_FATFS_DIR_OPS_H
#define K10D_FATFS_DIR_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsDirOps (20 FATFS path-resolution / directory-entry / cluster-chain helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x1053ac22..0x1053be68.
 */

int process_buffered_data_block(void *param_1,void *param_2);
int validate_and_swap_block_fields(void *param_1,int *param_2,void *param_3);
int send_two_word_command_pair(void *param_1,int param_2,uint param_3);
int resolve_file_path_and_read(int param_1,char *param_2,int *param_3,int *param_4,int *param_5);
int init_lens_update_context_1053b0ae(void *param_1,void *param_2);
uint32_t match_lens_fw_info_fields(void *param_1,void *param_2,int param_3);
uint32_t validate_lens_fw_update_params(int param_1,void *param_2);
uint32_t allocate_lens_update_buffers_1053b1e4(int param_1,uint *param_2);
int allocate_lens_update_buffers_1053b310(int param_1,uint *param_2);
uint32_t scan_lens_fw_update_blocks(int param_1,int param_2);
uint32_t write_lens_fw_byte(void *param_1,void *param_2,uint param_3,uint param_4,uint param_5);
uint32_t pack_lens_fw_crc_table(uint32_t param_1,void *param_2,uint *param_3);
int transfer_buffer_in_chunks_1053b78e(int param_1,void *param_2,uint param_3,int param_4,uint *param_5);
uint32_t write_packed_nibble_to_buffer(uint32_t param_1,void *param_2,uint param_3,uint param_4);
uint32_t strip_matching_pairs_from_buffer(int param_1,int param_2);
int init_lens_update_context_1053b932(int param_1,uint *param_2);
uint32_t write_buffer_in_chunks_1053b988(int param_1,uint *param_2);
int process_sequential_data_blocks(void *param_1,uint *param_2,uint param_3,uint param_4,uint param_5);
int transmit_data_block_with_progress(void *param_1,uint *param_2,uint *param_3);
int validate_segmented_data_table(void *param_1,uint *param_2,uint param_3,uint *param_4);

#endif /* K10D_FATFS_DIR_OPS_H */