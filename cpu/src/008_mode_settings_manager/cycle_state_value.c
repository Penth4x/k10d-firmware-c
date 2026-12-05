/* @k10d cycle_state_value @ 0x10366d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool cycle_state_value(cls_105577f8 *mode_obj, int direction)

{
  int idx;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = *(int *)((int)mode_obj + 0x18);
  idx = iVar3 + -1;
  if (direction == 0) {
    switch (idx) {
    case 0:
      uVar2 = 2;
      break;
    case 1:
      uVar2 = 3;
      break;
    case 2:
      uVar2 = 4;
      break;
    case 3:
      uVar2 = 5;
      break;
    case 4:
      uVar2 = 6;
      break;
    case 5:
      uVar2 = 1;
      break;
    default:
      goto switchD_10366d84_default;
    }
  }
  else {
    switch (idx) {
    case 0:
      uVar2 = 6;
      break;
    case 1:
      uVar2 = 1;
      break;
    case 2:
      uVar2 = 2;
      break;
    case 3:
      uVar2 = 3;
      break;
    case 4:
      uVar2 = 4;
      break;
    case 5:
      uVar2 = 5;
      break;
    default:
      goto switchD_10366d84_default;
    }
  }
  *(uint32_t *)((int)mode_obj + 0x18) = uVar2;
switchD_10366d84_default:
  return iVar3 != *(int *)((int)mode_obj + 0x18);
}
