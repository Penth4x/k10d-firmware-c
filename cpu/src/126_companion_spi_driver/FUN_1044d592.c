/* @k10d FUN_1044d592 @ 0x1044d592
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_on_offset_field 0x1044d582)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d592(uint32_t param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (param_2 == 0) {
    uVar2 = 0;
  }
  else if (param_2 == 1) {
    uVar2 = 0x8000;
  }
  else if (param_2 == 2) {
    uVar2 = 0xc000;
  }
  else if (param_2 == 3) {
    uVar2 = 0x4000;
  }
  uVar1 = DAT_40128102;
  DAT_40128102 = uVar1 & 0x30 | uVar2;
  return;
}
