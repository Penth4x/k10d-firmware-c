/* @k10d process_object_state_change_1047b99e @ 0x1047b99e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "fat_drive_desc.h"

void process_object_state_change_1047b99e(int param_1, uint32_t param_2, uint32_t param_3)
{
  int iVar1;
  bool bVar2;
  uint16_t auStack_c[2];
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    auStack_c[0] = *(uint16_t *)(iVar1 + 8);
    auStack_c[1] = *(uint16_t *)(iVar1 + 10);
    if (*(int *)(iVar1 + 4) == 1) {
      iVar1 = process_object_with_helper_chain((int)(param_1),(uint16_t *)(&auStack_c[0]),(ushort *)(*(uint32_t *)(iVar1 + 0xc)));
      bVar2 = iVar1 == 0;
    }
    else if (*(int *)(iVar1 + 4) == 3) {
      iVar1 = dispatch_state_transition_1047bfb0(param_1,(short *)(&auStack_c[0]),(short *)(*(uint32_t *)(iVar1 + 0xc)));
      bVar2 = iVar1 == 0;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(uint32_t *)(param_1 + 0x34) = 1;
    }
    else {
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}
