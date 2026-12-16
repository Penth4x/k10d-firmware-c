/* @k10d FUN_104532f4 @ 0x104532f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104532f4(uint32_t param_1,uint32_t param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0xf8;
  switch(param_2) {
  case 0:
    DAT_40030000 = bVar1;
    break;
  case 1:
    DAT_40030000 = bVar1 | 1;
    break;
  case 2:
    DAT_40030000 = bVar1 | 2;
    break;
  case 3:
    DAT_40030000 = bVar1 | 3;
    break;
  case 4:
    DAT_40030000 = bVar1 | 4;
    break;
  case 6:
    DAT_40030000 = bVar1 | 6;
  default:
    break;
  }
  return;
}
