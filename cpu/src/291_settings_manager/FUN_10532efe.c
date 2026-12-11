/* @k10d FUN_10532efe @ 0x10532efe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 291_settings_manager (address-natural: after map_index_to_offset_10532eae 0x10532eae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10532efe(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 & 0xff) != 0) {
    switch((int)param_2 >> 8 & 0xff) {
    case 0:
      uVar1 = 0;
      break;
    case 1:
      uVar1 = 1;
      break;
    case 2:
      uVar1 = 1;
      break;
    case 3:
      uVar1 = 3;
      break;
    case 4:
      uVar1 = 2;
      break;
    case 5:
      uVar1 = 4;
    }
  }
  return uVar1;
}
