/* @k10d FUN_104e02d0 @ 0x104e02d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 250_param_node_manager (address-natural: after invoke_virtual_slot_2_on_member 0x104e0290)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e02d0(uint32_t *param_1)

{
  *(uint16_t *)(param_1 + 1) = 0;
  param_1[10] = 0;
  *(uint8_t *)(param_1 + 0x11) = 0;
  *param_1 = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[9] = 0;
  param_1[0x14] = 0;
  *(uint8_t *)(param_1 + 0x17) = 1;
  param_1[0x16] = 0xc;
  param_1[0x12] = 3;
  return;
}
