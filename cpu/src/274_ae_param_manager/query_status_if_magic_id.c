/* @k10d query_status_if_magic_id @ 0x10517472
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

uint query_status_if_magic_id(uint32_t param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  
  uVar1 = 0;
  if (param_2 == 0xc4a5) {
    uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),0xc4a5,7,0,0);
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}
