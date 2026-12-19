/* @k10d cpucom_button_status_copy_in @ 0x10460d20
 * unit: 137_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_button_status_copy_in(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 9;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 4) = *(uint8_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}
