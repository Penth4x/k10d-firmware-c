/* @k10d FUN_10478c5a @ 0x10478c5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 167_settings_manager (address-natural: after check_division_result_within_limit 0x10478bb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_10478c5a(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0xea4c);
  do {
    if (iVar1 == 0) {
LAB_10478c86:
      return iVar1 != 0;
    }
    param_2 = param_2 + -1;
    if (param_2 == 0) {
      if (iVar1 != 0) {
        iVar2 = 0x3c;
        do {
          iVar2 = iVar2 + -4;
          *(uint32_t *)(iVar2 + param_3) = *(uint32_t *)(iVar2 + iVar1);
        } while (iVar2 != 0);
      }
      goto LAB_10478c86;
    }
    iVar1 = *(int *)(iVar1 + 0x38);
  } while( true );
}
