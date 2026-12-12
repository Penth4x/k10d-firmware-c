/* @k10d FUN_100f07dc @ 0x100f07dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_100f07dc(void)

{
  (*(volatile uint32_t *)0x10000554) = 0x55;
  (*(volatile uint32_t *)0x10000aaa) = 0x90;
  (*(volatile uint32_t *)0x100000aa) = 0x98;
  return (*(volatile uint32_t *)0x1000009e);
}
