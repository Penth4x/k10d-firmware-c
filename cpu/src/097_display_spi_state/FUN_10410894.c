/* @k10d FUN_10410894 @ 0x10410894
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 097_display_spi_state (address-natural: after read_four_values_via_helper_104107e2 0x104107e2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10410894(int param_1,uint8_t *param_2)

{
  *(uint8_t *)(param_1 + 0xc3) = *param_2;
  *(uint8_t *)(param_1 + 0xc4) = param_2[1];
  *(uint8_t *)(param_1 + 0xc5) = param_2[2];
  *(uint8_t *)(param_1 + 0xc6) = param_2[3];
  *(uint8_t *)(param_1 + 199) = 0;
  *(uint16_t *)(param_1 + 200) = *(uint16_t *)(param_2 + 6);
  return;
}
