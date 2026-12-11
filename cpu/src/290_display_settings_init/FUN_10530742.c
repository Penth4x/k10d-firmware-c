/* @k10d FUN_10530742 @ 0x10530742
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 290_display_settings_init (address-natural: after free_object_if_flag_set_1053070a 0x1053070a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10530742(uint32_t param_1,uint32_t param_2,int param_3)

{
  int r0_in;
  uint8_t *r1_in;
  int r2_in;
  
  while( true ) {
    *(uint8_t *)(r0_in + 1 + param_3) = r1_in[1];
    *(uint8_t *)(r0_in + 2 + param_3) = r1_in[2];
    *(uint8_t *)(param_3 + r0_in + 3) = r1_in[3];
    r1_in = r1_in + 4;
    r2_in = r2_in + -1;
    r0_in = r0_in + 4;
    if (r2_in < 0) break;
    *(uint8_t *)(r0_in + param_3) = *r1_in;
  }
  return;
}
