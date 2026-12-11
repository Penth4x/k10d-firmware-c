/* @k10d FUN_10460cf6 @ 0x10460cf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cls_105a705c_delete 0x10460c80)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10460cf6(int param_1,int param_2)

{
  int r13_in;
  
  do {
    r13_in = r13_in + -1;
    *(uint8_t *)(r13_in + param_2) = *(uint8_t *)(r13_in + param_1);
  } while (r13_in != 0);
  return;
}
