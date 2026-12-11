/* @k10d FUN_1045b18e @ 0x1045b18e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 128_ev_display_mapping (address-natural: after map_mode_code_to_index_1045b126 0x1045b126)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045b18e(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  default:
    uVar1 = 0x10;
    break;
  case 3:
  case 4:
    uVar1 = 3;
    break;
  case 5:
    uVar1 = 5;
    break;
  case 8:
    uVar1 = 8;
    break;
  case 0xb:
  case 0xc:
    uVar1 = 0xb;
    break;
  case 0xd:
    uVar1 = 0xd;
    break;
  case 0x10:
    uVar1 = 0x10;
  }
  return uVar1;
}
