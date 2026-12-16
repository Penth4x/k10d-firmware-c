/* @k10d invoke_virtual_slot_two_104609c8 @ 0x104609c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t invoke_virtual_slot_two_104609c8(cls_105a6f84 *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  uint32_t uVar1;
  
  uVar1 = (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,2);
  return uVar1;
}
