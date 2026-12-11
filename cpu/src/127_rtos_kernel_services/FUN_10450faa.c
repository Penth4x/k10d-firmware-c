/* @k10d FUN_10450faa @ 0x10450faa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_gpio_key_port_bit6 0x10450f98)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_10450faa(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = (*(volatile uint32_t *)0x40060004);
  return (uVar1 & 0x40) != 0;
}
