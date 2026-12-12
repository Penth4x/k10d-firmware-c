/* @k10d FUN_1045361a @ 0x1045361a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10453606 0x10453606)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_1045361a(uint32_t param_x0)

{
  uint32_t hi;
  /* two byte registers, read high byte first as stock does (ldub 0x40030007, then ldub 0x40030008) */
  hi = *(volatile uint8_t *)0x40030007;
  return (uint16_t)((hi << 8) | *(volatile uint8_t *)0x40030008);
}
