/* @k10d check_flag_and_set_bit @ 0x104a532e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x44 in a struct and sets a boolean value in a target.
 * summary:
 *   The function calls settings_getter with a pointer from param_1+0x44 and the constant
 *   0xa7. It then calls write_word_to_dynamic_array with param_2, 0, and a boolean result
 *   indicating if the first call returned 1. The specific roles of the callees and the data
 *   structures are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_hometown_dst(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xa7);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(cVar1 == '\x01'));
  return;
}
