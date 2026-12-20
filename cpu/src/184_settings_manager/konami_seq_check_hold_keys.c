/* @k10d konami_seq_check_hold_keys @ 0x1048967e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t konami_seq_check_hold_keys(uint32_t param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = (((vtbl_entry*)(*param_2))[2].fn)
                      ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,
                       *(uint32_t *)(iVar2 + 0x105b3828/*ROM*/));
    if (iVar1 == 0) {
      return 0;
    }
    iVar2 = iVar2 + 4;
  } while (iVar2 < 8);
  return 1;
}
