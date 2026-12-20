/* @k10d dispatch_param_by_type_1051caaa @ 0x1051caaa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a value from param_3 to one of two callees based on a type field in param_2.
 * summary:
 *   Checks the short at offset 2 of param_2. If it is 4, calls write_to_dynamic_array with
 *   the full 32-bit value at param_3+4. If it is 3, calls write_word_to_dynamic_array with
 *   the 16-bit value at param_3+4. The callees are unnamed, so the specific subsystem
 *   (e.g., exposure, AF) cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void dispatch_param_by_type_1051caaa(uint32_t param_1,void *param_2,int param_3)

{
  if (*(short *)((int)param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)((int)param_2),0,*(uint32_t *)(param_3 + 4));
  }
  else if (*(short *)((int)param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,(short)*(uint32_t *)(param_3 + 4));
  }
  return;
}
