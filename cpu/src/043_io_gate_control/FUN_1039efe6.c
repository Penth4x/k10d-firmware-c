/* @k10d FUN_1039efe6 @ 0x1039efe6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 78 bytes)
 * unit: 043_io_gate_control (address-natural: after get_mode_flag_and_notify 0x1039eee0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_1039efe6(int param_1,int param_2)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0xd7) = 1;
  if ((*(char *)(param_1 + 0xc0) == '\0') && (*(char *)(param_1 + 0xc1) == '\0')) {
    if (param_2 == (int)_DAT_105bb5f8/*ROM*/) {
      iVar1 = 0x84;
    }
    else if (param_2 == (int)_DAT_105bb5fc/*ROM*/) {
      iVar1 = 0x80;
    }
    else {
      iVar1 = 0x68;
      if (param_2 != (int)_DAT_105bb600/*ROM*/) {
        iVar1 = 0x60;
      }
    }
  }
  else {
    iVar1 = 0x60;
  }
  return *(uint32_t *)(iVar1 + param_1);
}
