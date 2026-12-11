/* @k10d FUN_104417d4 @ 0x104417d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104417d4(int param_1,uint16_t param_2)

{
  **(uint16_t **)(param_1 + 0x14) = param_2;
  return;
}
