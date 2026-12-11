/* @k10d FUN_1053386c @ 0x1053386c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 291_settings_manager (address-natural: after map_index_to_offset_10532eae 0x10532eae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1053386c(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  switch(param_2 >> 8 & 0xff) {
  case 1:
    uVar1 = 0x5c;
    break;
  case 2:
    uVar1 = 0x5c;
    break;
  case 3:
    uVar1 = 0x5e;
    break;
  case 4:
    uVar1 = 0x5d;
    break;
  case 5:
    uVar1 = 0x5f;
  }
  return uVar1;
}
