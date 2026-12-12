/* @k10d FUN_10008230 @ 0x10008230
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 80 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10008230(ushort *param_1,ushort param_2)

{
  uint32_t uVar1;
  uint16_t uStack_a;
  
  uVar1 = 1;
  do {
    uStack_a = *param_1;
    if ((uStack_a & 0x80) == (param_2 & 0x80)) {
      uStack_a = 0;
      break;
    }
  } while ((uStack_a & 0x20) == 0);
  if (((uStack_a & 0x20) != 0) && ((*param_1 & 0x80) != (param_2 & 0x80))) {
    FUN_100081e6();
    uVar1 = 0;
  }
  return uVar1;
}
