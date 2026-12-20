/* @k10d copy_structured_record_10507034 @ 0x10507034
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_drive_desc.h"

void copy_structured_record_10507034(uint8_t *param_1,void *param_2)

{
  uint8_t uVar2;
  uint32_t uVar1;
  
  uVar2 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)(param_2));
  *param_1 = uVar2;
  uVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)((int)param_2));
  param_1[1] = (char)uVar1;
  uVar2 = fat_drive_desc_is_present((FatDriveDesc *)(uintptr_t)((int)(param_2)));
  param_1[2] = uVar2;
  param_1[3] = *(uint8_t *)((int)param_2 + 1);
  param_1[4] = *(uint8_t *)((int)param_2 + 2);
  param_1[5] = *(uint8_t *)((int)param_2 + 3);
  param_1[6] = *(uint8_t *)((int)param_2 + 4);
  param_1[7] = *(uint8_t *)((int)param_2 + 5);
  return;
}
