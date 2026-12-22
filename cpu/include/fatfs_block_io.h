#ifndef K10D_FATFS_BLOCK_IO_H
#define K10D_FATFS_BLOCK_IO_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsBlockIo (12 flat C FATFS data transfer & block I/O helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 * VA range: 0x10540236..0x10543f10.
 */

int fatfs_opendir(uint32_t param_1,int param_2);
int fatfs_read(uint32_t param_1,int param_2,uint param_3,int *param_4);
int fatfs_unlink(char *param_1);
int fatfs_rename(uint32_t param_1,uint32_t param_2);
int fatfs_raw_set_cwd(void *param_1,uint param_2);
int fatfs_raw_get_cwd(void *param_1,int param_2);
int fatfs_mount(void);
int fatfs_process_buffer_with_status_check(char *param_1,void *param_2);
int fatfs_sync(void *param_1);
int fatfs_start_update_if_flag_clear(void *param_1);
int fatfs_write(uint32_t param_1,void *param_2,uint param_3,int *param_4);
int fatfs_transfer_data_blocks_with_checksum(int param_1,uint param_2,uint param_3,void *param_4,int *param_5);

#endif /* K10D_FATFS_BLOCK_IO_H */