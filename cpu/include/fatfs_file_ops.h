#ifndef K10D_FATFS_FILE_OPS_H
#define K10D_FATFS_FILE_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * FatfsFileOps (12 flat C FATFS file operation helpers).
 * Consolidated from cpu/src/294_runtime_lib_fatfs_lens_update/.
 * VA range: 0x1053f278..0x1053fcb4.
 */

int fatfs_sync_handle(char *param_1);
int fatfs_stat_handle(uint32_t param_1,int param_2);
int fatfs_get_attr(char *param_1,uint8_t *param_2);
int fatfs_truncate(void *param_1,uint8_t *param_2,int param_3);
int fatfs_unmount_vol(void *param_1);
int fatfs_get_free_space(void *param_1,uint32_t *param_2,int *param_3,int param_4);
int fatfs_format_drive(void *param_1,char *param_2);
int fatfs_mount_drive_slot(char *name_str, void *payload_src, int record_word);
int fatfs_seek(uint32_t param_1,uint param_2,ushort param_3,int *param_4);
int fatfs_mkdir(uint32_t param_1,uint32_t param_x1);
int fatfs_send_lens_command_block(void *param_1,int param_2,int param_3,uint param_4,uint *param_5);
int fatfs_open(uint32_t param_1,uint param_2,uint param_3);

#endif /* K10D_FATFS_FILE_OPS_H */