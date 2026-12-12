/* @k10d FUN_100081e6 @ 0x100081e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_100081e6(void)

{
  (*(volatile uint32_t *)0x10000aaa) = 0xf0;
  return;
}
