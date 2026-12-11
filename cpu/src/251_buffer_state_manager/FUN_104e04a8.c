/* @k10d FUN_104e04a8 @ 0x104e04a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 251_buffer_state_manager (address-natural: after get_field_at_offset_0x18 0x104e0480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e04a8(uint32_t *param_1)

{
  *param_1 = 0xffffffff;
  *(uint16_t *)(param_1 + 1) = 0xffff;
  param_1[2] = 0xffff;
  param_1[3] = 0xffffffff;
  *(uint16_t *)(param_1 + 4) = 0xffff;
  param_1[5] = 0xffffffff;
  param_1[6] = 0xffffffff;
  param_1[7] = 0xffffffff;
  param_1[8] = 0xffffffff;
  param_1[9] = 0xffffffff;
  return;
}
