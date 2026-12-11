/* @k10d FUN_1044d618 @ 0x1044d618
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_on_offset_field 0x1044d582)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d618(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128102;
  DAT_40128102 = uVar1 & 0xc000 | param_2;
  return;
}
