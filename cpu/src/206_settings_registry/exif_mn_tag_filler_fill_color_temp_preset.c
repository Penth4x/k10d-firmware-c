/* @k10d write_four_bytes_to_mmio_block_104a5c9c @ 0x104a5c9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_color_temp_preset(uint32_t param_1,void *param_2,uint32_t param_3)

{
  uint32_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  
  uVar1 = exif_mn_tag_filler_get_cal_table_a((int)(param_1), (int)(param_3));
  uVar2 = exif_mn_tag_filler_encode_obfuscated_u16((uint32_t)(param_1), (short)(uVar1));
  uVar3 = exif_mn_tag_filler_get_cal_table_b((int)(param_1), (int)(param_3));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),0,(char)((ushort)uVar2 >> 8));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),1,(char)uVar2);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),2,(char)((ushort)uVar3 >> 8));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),3,(char)uVar3);
  return;
}
