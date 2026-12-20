/* @k10d dispatch_event_by_type_104d0518 @ 0x104d0518
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

uint32_t dispatch_event_by_type_104d0518(int param_1, int param_2, uint32_t param_x2)

{
  uint32_t uVar1;
  
  if (param_2 != 0) {
    uVar1 = *(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + 0x1c) + 4);
    if (*(short *)(param_2 + 2) == 3) {
      exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)uVar1);
      return 1;
    }
    if (*(short *)(param_2 + 2) == 4) {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
      return 1;
    }
  }
  return 0;
}
