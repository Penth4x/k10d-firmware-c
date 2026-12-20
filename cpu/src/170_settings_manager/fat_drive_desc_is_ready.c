/* @k10d fat_drive_desc_is_ready @ 0x1047e61c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t fat_drive_desc_is_ready(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = fat_drive_desc_is_valid((char *)(uint32_t)param_1);
  if ((iVar1 != 0) && (*(char *)(param_1 + 4) == '\0')) {
    uVar2 = 1;
  }
  return uVar2;
}
