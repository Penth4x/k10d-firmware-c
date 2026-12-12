/* @k10d FUN_100f0742 @ 0x100f0742
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_100f0742(void)

{
  (*(volatile uint32_t *)0x10000aaa) = 0xf0;
  return;
}
