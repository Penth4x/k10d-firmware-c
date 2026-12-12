/* @k10d FUN_100081f2 @ 0x100081f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_100081f2(uint16_t *param_1)

{
  (*(volatile uint32_t *)0x10000aaa) = 0xaa;
  (*(volatile uint32_t *)0x10000554) = 0x55;
  *param_1 = 0x30;
  return;
}
