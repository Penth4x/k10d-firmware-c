/* @k10d FUN_1045744e @ 0x1045744e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_1045744e(uint32_t param_x0)

{
  uint uVar1;
  
  uVar1 = DAT_40090034/*RTC*/;
  return uVar1 & 0x3ffffff;
}
