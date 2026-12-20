/* ---------------------------------------------------------------------------
 * fat16_formatter.h — Fat16Formatter (vtable 0x105ab6a0, 0x34 bytes, derives FatFormatter: standard FAT12/16/32 geometry formatter), 7 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef FAT16_FORMATTER_H
#define FAT16_FORMATTER_H

#include "frv_intrinsics.h"
#include "structs.h"

int fat16_formatter_new(cls_105ab6a0 *param_1);
void fat16_formatter_delete(cls_105ab6a0 *param_1,uint param_2);
uint32_t fat16_formatter_prepare(cls_105ab6a0 *param_1,int param_2);
uint32_t fat16_formatter_calc_spc(uint32_t param_1,uint param_2);
uint32_t fat16_formatter_calc_fat_bits(uint32_t param_1,uint param_2);
uint fat16_formatter_calc_fat_sectors(int param_1);
uint32_t fat16_formatter_calc_rsvd_sectors(uint32_t param_1,uint param_2);

#endif /* FAT16_FORMATTER_H */
