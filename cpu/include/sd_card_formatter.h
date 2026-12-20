/* ---------------------------------------------------------------------------
 * sd_card_formatter.h — SdCardFormatter (vtable 0x105ab6c0, 0x34 bytes, derives FatFormatter: SD-spec AU/boundary-aligned formatter), 16 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef SD_CARD_FORMATTER_H
#define SD_CARD_FORMATTER_H

#include "frv_intrinsics.h"
#include "structs.h"

int sd_card_formatter_new(cls_105ab6c0 *param_1);
void sd_card_formatter_delete(cls_105ab6c0 *param_1,uint param_2);
uint32_t sd_card_formatter_prepare(cls_105ab6c0 *param_1,int param_2);
void sd_card_formatter_layout_fat12_16(int param_1);
void sd_card_formatter_layout_fat32(int param_1);
uint32_t sd_card_formatter_calc_fat_bits(uint32_t param_1,uint param_2);
uint32_t sd_card_formatter_calc_heads(uint32_t param_1,uint param_2);
uint32_t sd_card_formatter_calc_sec_per_track(uint32_t param_1,uint param_2);
uint32_t sd_card_formatter_calc_bu_sectors(uint32_t param_1,uint param_2);
uint32_t sd_card_formatter_calc_spc(uint32_t param_1,uint param_2);
uint32_t sd_card_formatter_calc_rsvd_sectors(uint32_t param_1,uint param_2);
uint sd_card_formatter_calc_fat12_16_sec(uint32_t param_1,int param_2,int param_3);
short sd_card_formatter_calc_nom_hidden(uint32_t param_1,short param_2);
uint sd_card_formatter_align_up(uint32_t param_1,int param_2,uint param_3);
uint sd_card_formatter_calc_fat32_sec(uint32_t param_1,int param_2,int param_3);
short sd_card_formatter_calc_au_offset(uint32_t param_1,short param_2,short param_3);

#endif /* SD_CARD_FORMATTER_H */
