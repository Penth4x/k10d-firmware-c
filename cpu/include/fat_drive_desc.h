/* ---------------------------------------------------------------------------
 * fat_drive_desc.h — FatDriveDesc (6-byte drive descriptor), 7 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DRIVE_DESC_H
#define FAT_DRIVE_DESC_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

/* 6-byte drive descriptor; byte meanings not yet decoded (valid = b0,b1,b3 set and b2,b5 clear; ready = valid && !b4) */
typedef struct FatDriveDesc {
  uint8_t b[6];
} FatDriveDesc;

_Static_assert(sizeof(FatDriveDesc) == 6, "FatDriveDesc size");

void fat_drive_desc_new(FatDriveDesc *self);
void fat_drive_desc_delete(FatDriveDesc *self, uint flags);
uint32_t fat_drive_desc_is_valid(FatDriveDesc *self);
uint32_t fat_drive_desc_is_ready(FatDriveDesc *self);
uint32_t fat_drive_desc_is_present(FatDriveDesc *self);
void fat_drive_desc_clear(FatDriveDesc *self);
void fat_drive_desc_reset(FatDriveDesc *self);

#endif /* FAT_DRIVE_DESC_H */
