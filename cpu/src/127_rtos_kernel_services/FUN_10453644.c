/* @k10d FUN_10453644 @ 0x10453644
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10453630 0x10453630)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t FUN_10453644(uint32_t param_x0)

{
  uint32_t hi;
  /* two byte registers, read high byte first as stock does (ldub 0x40030009, then ldub 0x4003000a) */
  hi = *(volatile uint8_t *)0x40030009;
  return (uint16_t)((hi << 8) | *(volatile uint8_t *)0x4003000a);
}
