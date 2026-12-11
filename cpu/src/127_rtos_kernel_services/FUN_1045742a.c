/* @k10d FUN_1045742a @ 0x1045742a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045742a(uint32_t param_1,uint param_2)

{
  DAT_40090030/*RTC*/ = param_2 & 0x3ffffc0;
  return;
}
