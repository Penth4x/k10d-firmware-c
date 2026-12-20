/* @k10d forward_flag_from_object_field @ 0x104a5b54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_noise_reduction(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(*(char *)(*(int *)(param_1 + 0x58) + 0x4e6) != '\0'));
  return;
}
