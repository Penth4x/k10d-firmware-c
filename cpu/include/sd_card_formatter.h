/* ---------------------------------------------------------------------------
 * sd_card_formatter.h — SdCardFormatter (vtable 0x105ab6c0, 0x34 bytes, derives FatFormatter: SD-spec AU/boundary-aligned formatter), 16 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef SD_CARD_FORMATTER_H
#define SD_CARD_FORMATTER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "fat_formatter.h"

typedef struct SdCardFormatter {
  FatFormatter base;  /* +0x00..+0x33 (vtable @+0x30 = 0x105ab6c0) */
} SdCardFormatter;

_Static_assert(offsetof(SdCardFormatter, base.vtable) == 0x30, "SdCardFormatter.vtable");
_Static_assert(sizeof(SdCardFormatter) == 0x34, "SdCardFormatter size");

SdCardFormatter *sd_card_formatter_new(SdCardFormatter *self);
void sd_card_formatter_delete(SdCardFormatter *self, uint flags);
uint32_t sd_card_formatter_prepare(SdCardFormatter *self, int param_2);
void sd_card_formatter_layout_fat12_16(SdCardFormatter *self);
void sd_card_formatter_layout_fat32(SdCardFormatter *self);
uint32_t sd_card_formatter_calc_fat_bits(SdCardFormatter *self, uint total_sec);
uint32_t sd_card_formatter_calc_heads(SdCardFormatter *self, uint total_sec);
uint32_t sd_card_formatter_calc_sec_per_track(SdCardFormatter *self, uint total_sec);
uint32_t sd_card_formatter_calc_bu_sectors(SdCardFormatter *self, uint total_sec);
uint32_t sd_card_formatter_calc_spc(SdCardFormatter *self, uint total_sec);
uint32_t sd_card_formatter_calc_rsvd_sectors(SdCardFormatter *self, uint clusters);
uint sd_card_formatter_calc_fat12_16_sec(SdCardFormatter *self, int param_2, int param_3);
short sd_card_formatter_calc_nom_hidden(SdCardFormatter *self, short param_2);
uint sd_card_formatter_align_up(SdCardFormatter *self, int param_2, uint param_3);
uint sd_card_formatter_calc_fat32_sec(SdCardFormatter *self, int param_2, int param_3);
short sd_card_formatter_calc_au_offset(SdCardFormatter *self, short param_2, short param_3);

#endif /* SD_CARD_FORMATTER_H */
