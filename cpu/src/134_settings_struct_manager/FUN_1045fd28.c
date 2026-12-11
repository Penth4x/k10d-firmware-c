/* @k10d FUN_1045fd28 @ 0x1045fd28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 134_settings_struct_manager (address-natural: after read_byte_and_mask_1045fd04 0x1045fd04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045fd28(int param_1,int param_2)

{
  uint8_t r1_in;
  int r13_in;
  char in_ZF;
  
  while (*(uint8_t *)(r13_in + param_1) = r1_in, in_ZF == '\0') {
    r13_in = r13_in + -1;
    r1_in = *(uint8_t *)(r13_in + param_2);
    in_ZF = r13_in == 0;
  }
  return;
}
