/* @k10d FUN_1045f4b4 @ 0x1045f4b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 132 bytes)
 * unit: 133_settings_manager (address-natural: after extract_field_from_param_table 0x1045f43e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045f4b4(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((param_2 == 0) || (param_2 == 3)) {
    uVar1 = 0;
    if ((*(char *)(param_1 + 4 + *(int *)(&DAT_105a5fcc/*ROM*/ + param_2 * 8) + 1) != '\0') ||
       ((*(byte *)(param_1 + 4 + *(int *)(&DAT_105a5fcc/*ROM*/ + param_2 * 8)) & 7) != 0)) {
      uVar1 = 1;
    }
  }
  else if (param_2 == 8) {
    uVar1 = 0;
    if ((*(char *)(param_1 + 4 + (*(volatile uint32_t *)0x105a600c) + 1) != '\0') ||
       (*(char *)(param_1 + 4 + (*(volatile uint32_t *)0x105a600c)) != '\0')) {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
    if ((*(byte *)(*(int *)(&DAT_105a5fcc/*ROM*/ + param_2 * 8) + param_1 + 4) &
        (&DAT_105a5fd0/*ROM*/)[param_2 * 8]) == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
