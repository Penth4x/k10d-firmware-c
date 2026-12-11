/* @k10d FUN_10475306 @ 0x10475306
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 167_settings_manager (address-natural: after add_offset_to_struct_field 0x104752f6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
ushort FUN_10475306(int param_1)

{
  ushort uVar1;
  
  uVar1 = *(short *)(param_1 + 0x2a) + 100;
  if (uVar1 <= *(ushort *)(param_1 + 0x68)) {
    uVar1 = 0;
  }
  return uVar1;
}
