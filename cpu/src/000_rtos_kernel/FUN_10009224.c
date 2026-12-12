/* @k10d FUN_10009224 @ 0x10009224
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10009224(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5)

{
  (*(code *)0x80000cae/*SDRAM*/)();
  (*(code *)0x80000cbc/*SDRAM*/)(param_3,param_4,param_5);
  return;
}
