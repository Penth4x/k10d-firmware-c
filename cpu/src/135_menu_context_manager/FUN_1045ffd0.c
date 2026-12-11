/* @k10d FUN_1045ffd0 @ 0x1045ffd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 135_menu_context_manager (address-natural: after check_field_bit_or_string 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045ffd0(int param_1,int param_2)

{
  int r13_in;
  
  do {
    r13_in = r13_in + -1;
    *(uint8_t *)(r13_in + param_1) = *(uint8_t *)(r13_in + param_2);
  } while (r13_in != 0);
  return;
}
