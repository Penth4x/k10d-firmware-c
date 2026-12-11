/* @k10d FUN_1045c808 @ 0x1045c808
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 129_settings_pair_manager (address-natural: after read_byte_at_offset_seven 0x1045c802)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
byte FUN_1045c808(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 5);
  if (0xb < bVar1) {
    bVar1 = bVar1 - 0xc;
  }
  return bVar1;
}
