/* @k10d FUN_1044b956 @ 0x1044b956
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_two_byte_flags 0x1044b92c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044b956(int param_1,int param_2)

{
  uint8_t uVar1;
  
  uVar1 = 0x80;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  *(uint8_t *)(param_1 + 3) = uVar1;
  return;
}
