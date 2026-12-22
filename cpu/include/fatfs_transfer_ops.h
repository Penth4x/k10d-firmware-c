#ifndef K10D_FATFS_TRANSFER_OPS_H
#define K10D_FATFS_TRANSFER_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsTransferOps (16 FATFS data transfer/block operation helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/. VA range 0x10540162..0x105429bc.
 */

uint32_t check_lens_update_status(void *param_1,void *param_2,int param_3);
int validate_and_dispatch_update_request(uint32_t param_1,int param_2);
int run_seven_step_state_sequence_10540d3c(uint32_t param_1);
int run_seven_step_operation_sequence(char *param_1,uint param_2);
int populate_lens_info_struct(void *param_1,uint32_t *param_2);
int dispatch_lens_fw_update_step_10541460(uint32_t param_1);
int write_data_block_to_device(uint32_t param_1,uint param_2,uint *param_3);
int transfer_data_blocks_with_retry(void *param_1,int param_2,int param_3,uint32_t param_4,int *param_5,int *param_6,int *param_7);
int transmit_data_block_with_retry(void *param_1,int param_2,uint param_3,int *param_4);
int fetch_and_verify_buffer_entry(void *param_1,uint param_2,uint param_3,uint *param_4);
int write_matching_entry_field(void *param_1,int param_2,uint param_3,uint param_4);
uint32_t allocate_lens_update_context(void *param_1);
uint32_t free_lens_fw_update_buffers(void *param_1);
void clear_lens_fw_update_info(int param_1);
int lens_fw_get_block_ptr(void *param_1,uint param_2,int *param_3);
void clear_lens_update_entry(void *param_1,int param_2);
int init_param_struct_and_dispatch_1054019a(int param_1,void *param_2);

#endif /* K10D_FATFS_TRANSFER_OPS_H */