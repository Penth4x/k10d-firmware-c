/* @k10d fat_bpb_set_oem_name @ 0x1047f5d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_bpb_set_oem_name(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *param_1;
  iVar2 = 8;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 3) = *(uint8_t *)(iVar2 + param_2);
  } while (iVar2 != 0);
  return;
}
