/* @k10d FUN_10457132 @ 0x10457132
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 294 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after read_watch_counter_low_bits 0x1045704a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10457132(uint32_t param_1,short *param_2)

{
  DAT_40090016/*RTC*/ = *param_2 << 4 | param_2[1] & 0xfU;
  DAT_40090018/*RTC*/ = param_2[2] << 4 | param_2[3] & 0xfU;
  DAT_4009001a/*RTC*/ = param_2[4] << 4 | param_2[5] & 0xfU;
  DAT_4009001c/*RTC*/ = param_2[6] << 4 | param_2[7] & 0xfU;
  DAT_4009001e/*RTC*/ = param_2[8] << 4 | param_2[9] & 0xfU;
  DAT_40090020/*RTC*/ = param_2[10] << 4 | param_2[0xb] & 0xfU;
  DAT_40090022/*RTC*/ = param_2[0xc] << 4 | param_2[0xd] & 0xfU;
  DAT_40090024/*RTC*/ = param_2[0xe] << 4 | param_2[0xf] & 0xfU;
  DAT_40090026/*RTC*/ = param_2[0x10] << 4 | param_2[0x11] & 0xfU;
  DAT_40090028/*RTC*/ = param_2[0x12] << 4 | param_2[0x13] & 0xfU;
  DAT_4009002a/*RTC*/ = param_2[0x14] << 4 | param_2[0x15] & 0xfU;
  DAT_4009002c/*RTC*/ = param_2[0x16] << 4 | param_2[0x17] & 0xfU;
  DAT_4009002e/*RTC*/ = param_2[0x18] << 4 | param_2[0x19] & 0xfU;
  return;
}
