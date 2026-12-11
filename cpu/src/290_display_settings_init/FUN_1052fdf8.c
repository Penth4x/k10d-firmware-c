/* @k10d FUN_1052fdf8 @ 0x1052fdf8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 290_display_settings_init (address-natural: after init_four_sram_structs 0x1052fc84)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1052fdf8(int param_1,int param_2,int param_3)

{
  uint r0_in;
  uint r1_in;
  int r13_in;
  
  while( true ) {
    r0_in = r0_in + 1 & 0xffff;
    *(uint16_t *)(param_3 + r1_in * 2) = *(uint16_t *)(*(int *)(r13_in + param_2) + 0x1fe);
    if (0x7ff < r0_in) break;
    r13_in = *(int *)(param_1 + 0x18);
    r1_in = r0_in;
  }
  return 0;
}
