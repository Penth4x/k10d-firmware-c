/* @k10d copy_buffer_at_offset @ 0x104a69de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_unknown_3ff(int param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(char *)(*(int *)(param_1 + 0x58) + 0x510),0x20);
  return;
}
