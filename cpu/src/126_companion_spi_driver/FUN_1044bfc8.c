/* @k10d FUN_1044bfc8 @ 0x1044bfc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 110 bytes)
 * unit: 126_companion_spi_driver (address-natural: after build_two_string_concat_buffer 0x1044bf30)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1044bfc8(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 1;
    if (*param_1 != 2) {
      uVar1 = 0;
    }
    break;
  case 1:
    uVar1 = 0;
    if ((*param_1 == 2) || (*param_1 == 0)) {
      uVar1 = 1;
    }
    break;
  case 2:
    uVar1 = 0;
    if ((*param_1 == 2) || (*param_1 == 1)) {
      uVar1 = 1;
    }
    break;
  case 4:
    uVar1 = 1;
    if (*param_1 != 1) {
      uVar1 = 0;
    }
    break;
  case 5:
    uVar1 = 0;
    if ((*param_1 == 1) || (*param_1 == 0)) {
      uVar1 = 1;
    }
    break;
  case 8:
    uVar1 = 1;
    if (*param_1 != 2) {
      uVar1 = 0;
    }
  default:
    break;
  }
  return uVar1;
}
