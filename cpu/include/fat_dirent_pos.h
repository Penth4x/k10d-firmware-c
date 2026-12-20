/* ---------------------------------------------------------------------------
 * fat_dirent_pos.h — FatDirentPos (4-byte directory position record), 2 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef FAT_DIRENT_POS_H
#define FAT_DIRENT_POS_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

/* 4-byte FAT directory entry position record. */
typedef struct FatDirentPos {
  uint16_t h0;  /* +0x00: entry/sector index */
  uint8_t  b2;  /* +0x02: byte field */
  uint8_t  b3;  /* +0x03: byte field */
} FatDirentPos;

_Static_assert(sizeof(FatDirentPos) == 4, "FatDirentPos size");

void fat_dirent_pos_new(FatDirentPos *self);
void fat_dirent_pos_delete(FatDirentPos *self, uint flags);

#endif /* FAT_DIRENT_POS_H */
