/* @k10d FUN_1000933e @ 0x1000933e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 56 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1000933e(uint32_t param_1,uint param_2)

{
  (*(code *)0x80000cae/*SDRAM*/)();
  if ((int)param_2 < 0x18) {
    do {
      (*(code *)0x80000cbc/*SDRAM*/)(0x20,7,0xffff);
      param_2 = param_2 + 1 & 0xffff;
    } while (param_2 < 0x18);
  }
  return;
}
