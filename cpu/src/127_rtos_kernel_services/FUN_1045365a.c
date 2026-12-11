/* @k10d FUN_1045365a @ 0x1045365a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_1045365a(uint32_t param_x0)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar1 = DAT_4003000b;
  bVar2 = DAT_4003000c;
  bVar3 = DAT_4003000d;
  return (uint)bVar1 << 0x10 | (uint)bVar2 << 8 | (uint)bVar3;
}
