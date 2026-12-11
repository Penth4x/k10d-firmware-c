/* @k10d FUN_104570a6 @ 0x104570a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104570a6(uint32_t param_1,ushort param_2)

{
  DAT_4009000a/*RTC*/ = param_2 & 0xffe;
  return;
}
