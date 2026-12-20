/* @k10d fat_formatter_progress_begin @ 0x1047ee84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_formatter_progress_begin(int *param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(*param_1 + 4);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[2].fn)
              ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x51000,param_1[0xb]);
  }
  return;
}
