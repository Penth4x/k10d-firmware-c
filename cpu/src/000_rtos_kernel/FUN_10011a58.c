/* @k10d FUN_10011a58 @ 0x10011a58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 000_rtos_kernel (address-natural: after empty_kernel_stub_10011a1e 0x10011a1e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10011a58(void)

{
  uint16_t r1_in;
  short r2_in;
  short r12_in;
  int r13_in;
  int in_mdl;
  
  *(uint16_t *)(in_mdl + 0x6a001be8) = 0xffff;
  *(uint16_t *)(r13_in + (int)r2_in * (int)r12_in + 0x6a001be8) = r1_in;
  return;
}
