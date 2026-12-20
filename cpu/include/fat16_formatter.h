/* ---------------------------------------------------------------------------
 * fat16_formatter.h — Fat16Formatter (vtable 0x105ab6a0, 0x34 bytes, derives FatFormatter: standard FAT12/16/32 geometry formatter), 7 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef FAT16_FORMATTER_H
#define FAT16_FORMATTER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "fat_formatter.h"

typedef struct Fat16Formatter {
  FatFormatter base;  /* +0x00..+0x33 (vtable @+0x30 = 0x105ab6a0) */
} Fat16Formatter;

_Static_assert(offsetof(Fat16Formatter, base.vtable) == 0x30, "Fat16Formatter.vtable");
_Static_assert(sizeof(Fat16Formatter) == 0x34, "Fat16Formatter size");

Fat16Formatter *fat16_formatter_new(Fat16Formatter *self);
void fat16_formatter_delete(Fat16Formatter *self, uint flags);
uint32_t fat16_formatter_prepare(Fat16Formatter *self, int param_2);
uint32_t fat16_formatter_calc_spc(Fat16Formatter *self, uint total_sec);
uint32_t fat16_formatter_calc_fat_bits(Fat16Formatter *self, uint total_sec);
uint fat16_formatter_calc_fat_sectors(Fat16Formatter *self);
uint32_t fat16_formatter_calc_rsvd_sectors(Fat16Formatter *self, uint total_sec);

#endif /* FAT16_FORMATTER_H */
