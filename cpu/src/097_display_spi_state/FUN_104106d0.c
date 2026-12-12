/* @k10d FUN_104106d0 @ 0x104106d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_104106d0(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x7e;
  if (param_2 == 0) {
    iVar1 = 0x84;
  }
  return *(uint16_t *)(iVar1 + param_1);
}
