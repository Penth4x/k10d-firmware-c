/* @k10d FUN_100f078c @ 0x100f078c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 80 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_100f078c(volatile ushort *param_1,ushort param_2)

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
    FUN_100f0742();
    uVar1 = 0;
  }
  return uVar1;
}
