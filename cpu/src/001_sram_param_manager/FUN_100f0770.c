/* @k10d FUN_100f0770 @ 0x100f0770
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_100f0770(uint16_t *param_1,uint16_t param_2)

{
  /* Full AMD word program, matching stock (0x100f0770): AA 55 A0, then data.
   * Ghidra dropped the first AA write to 0x10000aaa (same class as ramflash_80000508). */
  (*(volatile uint16_t *)0x10000aaa) = 0xaa;
  (*(volatile uint16_t *)0x10000554) = 0x55;
  (*(volatile uint16_t *)0x10000aaa) = 0xa0;
  (*(volatile uint16_t *)param_1) = param_2;
  return;
}
