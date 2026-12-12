/* @k10d FUN_10011bc8 @ 0x10011bc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 000_rtos_kernel (address-natural: after update_timeout_queue_entry 0x10011b88)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10011bc8(int param_1)

{
  int r0_in;
  int r1_in;
  int r2_in;
  int r13_in;
  
  *(short *)(r13_in + r0_in) = (short)r2_in;
  *(uint16_t *)(r13_in + -0xc + r2_in * r1_in + param_1) = 0xffff;
  return;
}
