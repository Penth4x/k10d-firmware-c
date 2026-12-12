/* @k10d FUN_1000d3ce @ 0x1000d3ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 000_rtos_kernel (address-natural: after set_byte_at_offset_0x2f 0x1000d340)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000d3ce(void)

{
  *(uint *)(_DAT_6a003774 + 0x4c) = *(uint *)(_DAT_6a003774 + 0x4c) & 0xffffffef;
  return;
}
