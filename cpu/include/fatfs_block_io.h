#ifndef K10D_FATFS_BLOCK_IO_H
#define K10D_FATFS_BLOCK_IO_H

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsBlockIo (12 flat C FATFS data transfer & block I/O helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 * VA range: 0x10540236..0x10543f10.
 */

int fatfs_execute_lens_operation(uint32_t param_1,int param_2);
int fatfs_write_data_blocks_to_device(uint32_t param_1,int param_2,uint param_3,int *param_4);
int fatfs_run_seven_step_state_sequence_105406f4(char *param_1);
int fatfs_process_two_buffer_transfer(uint32_t param_1,uint32_t param_2);
int fatfs_write_buffer_to_device(void *param_1,uint param_2);
int fatfs_set_lens_update_state(void *param_1,int param_2);
int fatfs_allocate_lens_fw_buffer_10541184(void);
int fatfs_process_buffer_with_status_check(char *param_1,void *param_2);
int fatfs_run_two_step_helper(void *param_1);
int fatfs_start_update_if_flag_clear(void *param_1);
int fatfs_write_data_to_connected_device(uint32_t param_1,void *param_2,uint param_3,int *param_4);
int fatfs_transfer_data_blocks_with_checksum(int param_1,uint param_2,uint param_3,void *param_4,int *param_5);

#endif /* K10D_FATFS_BLOCK_IO_H */