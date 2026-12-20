/* @k10d copy_four_words_from_struct @ 0x104a6578
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads four 16-bit values from a struct at offsets 0x12-0x18 and passes them to a
 *   helper.
 * summary:
 *   The function dereferences a pointer stored at param_1+0x60 to get a base address. It
 *   then reads four consecutive 16-bit values from offsets 0x12, 0x14, 0x16, and 0x18 of
 *   that struct. Each value is passed to write_two_byte_value_104a7246 along with param_1
 *   and a flag of 1. Finally, it calls copy_bytes_to_struct_field with param_2, the first
 *   local buffer, and a size of 8. The specific camera subsystem is not identifiable from
 *   the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_sharpness_info(int param_1,int param_2)

{
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_10[2];
    uint8_t auStack_e[2];
    uint8_t auStack_c[2];
    uint8_t auStack_a[2];
  } frame_;
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_10,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x12),1);
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_e,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x14),1);
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_c,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x16),1);
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_a,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x18),1);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.auStack_10,8);
  return;
}
