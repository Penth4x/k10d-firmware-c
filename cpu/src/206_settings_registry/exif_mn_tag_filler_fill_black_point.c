/* @k10d write_four_values_to_target @ 0x104a5e0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_black_point(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4dc));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4de));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),2,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4e0));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),3,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4e2));
  return;
}
