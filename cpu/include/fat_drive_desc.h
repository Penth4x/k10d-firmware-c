/* ---------------------------------------------------------------------------
 * fat_drive_desc.h — FatDriveDesc (6-byte drive descriptor), 7 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DRIVE_DESC_H
#define FAT_DRIVE_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"

void fat_drive_desc_new(void *param_1);
void fat_drive_desc_delete(void *param_1,uint param_2);
uint32_t fat_drive_desc_is_valid(char *param_1);
uint32_t fat_drive_desc_is_ready(int param_1);
uint32_t fat_drive_desc_is_present(int param_1);
void fat_drive_desc_clear(uint8_t *param_1);
void fat_drive_desc_reset(uint8_t *param_1);

#endif /* FAT_DRIVE_DESC_H */
