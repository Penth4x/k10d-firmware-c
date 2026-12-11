/* @k10d FUN_10457084 @ 0x10457084
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10457084(uint32_t param_1,ushort param_2)

{
  DAT_40090008/*RTC*/ = param_2 & 0x1fe0;
  return;
}
