/* @k10d FUN_10453676 @ 0x10453676
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
byte FUN_10453676(uint32_t param_x0)

{
  byte bVar1;
  
  bVar1 = DAT_40030010;
  return bVar1 & 0xf;
}
