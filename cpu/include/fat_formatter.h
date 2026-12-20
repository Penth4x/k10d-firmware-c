/* ---------------------------------------------------------------------------
 * fat_formatter.h — FatFormatter (vtable 0x105aaf18 @+0x30, 0x34 bytes: MBR/BPB/FSInfo/FAT volume formatter), 21 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_FORMATTER_H
#define FAT_FORMATTER_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105aaf18 * fat_formatter_new(cls_105aaf18 *param_1);
void fat_formatter_delete(int param_1,uint param_2);
int fat_formatter_format(uint32_t *param_1,uint32_t *param_2);
bool fat_formatter_zero_sectors(cls_105ab6c0 *param_1,int param_2,uint param_3);
uint32_t fat_formatter_write_sectors(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void fat_formatter_reset_geometry(void *param_1);
uint32_t fat_formatter_write_mbr(cls_105aaebc *param_1,uint32_t param_2);
void fat_formatter_write_boot_sector(cls_105aaebc *param_1, uint32_t param_2);
uint32_t fat_formatter_write_fat16_boot(int *param_1,uint32_t param_2);
uint32_t fat_formatter_write_fat32_boot(int *param_1,uint32_t param_2);
uint32_t fat_formatter_write_fsinfo(cls_105aaebc *param_1,uint8_t *param_2);
void fat_formatter_clear_root_dir(cls_105aaebc *param_1);
uint32_t fat_formatter_write_fats(cls_105aaebc *param_1,uint8_t *param_2);
void fat_formatter_compute_total_steps(void *param_1);
uint32_t fat_formatter_steps_mbr(void);
uint32_t fat_formatter_steps_boot(int param_1);
uint32_t fat_formatter_steps_fsinfo(int param_1);
uint8_t fat_formatter_root_dir_sectors(int param_1);
int fat_formatter_steps_fats(int param_1);
void fat_formatter_progress_begin(int *param_1);
void fat_formatter_progress_step(int *param_1,uint32_t param_2);

#endif /* FAT_FORMATTER_H */
