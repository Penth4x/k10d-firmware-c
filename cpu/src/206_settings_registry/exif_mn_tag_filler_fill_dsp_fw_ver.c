/* @k10d write_four_inverted_bytes @ 0x104a538e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_dsp_fw_ver(int param_1,int param_2)

{
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,
               (byte)((ushort)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4d8) >> 8) ^ 0xff);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,(byte)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4d8) ^ 0xff);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,
               (byte)((ushort)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4da) >> 8) ^ 0xff);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,(byte)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4da) ^ 0xff);
  return;
}
