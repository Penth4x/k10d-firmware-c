/* @k10d FUN_104516b8 @ 0x104516b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_nibble_to_gpio_port 0x10450fbe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104516b8(void)

{
  ushort uVar1;
  
  uVar1 = DAT_4006002a/*KEYPAD*/;
  return (int)(uVar1 & 0xf00) >> 8;
}
