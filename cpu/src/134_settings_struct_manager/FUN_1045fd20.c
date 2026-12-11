/* @k10d FUN_1045fd20 @ 0x1045fd20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 134_settings_struct_manager (address-natural: after read_byte_and_mask_1045fd04 0x1045fd04)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045fd20(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x45;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 4) = *(uint8_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}
