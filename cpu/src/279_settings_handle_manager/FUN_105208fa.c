/* @k10d FUN_105208fa @ 0x105208fa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 279_settings_handle_manager (address-natural: after write_magic_to_offset_0x104 0x105208da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_105208fa(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  if (0 < param_3) {
    param_3 = param_3 + -3;
    if (2 < param_3) {
      iVar1 = param_1 + 4;
      do {
        *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_2);
        iVar3 = iVar2 + 2;
        *(uint8_t *)(iVar2 + 1 + iVar1) = *(uint8_t *)(iVar2 + 1 + param_2);
        iVar2 = iVar2 + 3;
        param_3 = param_3 + -3;
        *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(iVar3 + param_2);
      } while (-1 < param_3);
    }
    param_3 = param_3 + 2;
    if (-1 < param_3) {
      do {
        param_3 = param_3 + -1;
        *(uint8_t *)(iVar2 + param_1 + 4) = *(uint8_t *)(iVar2 + param_2);
        iVar2 = iVar2 + 1;
      } while (-1 < param_3);
    }
  }
  return;
}
