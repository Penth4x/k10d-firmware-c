/* @k10d FUN_10416bfc @ 0x10416bfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_and_call_helper_10416bd2 0x10416bd2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10416bfc(int param_1)

{
  if (*(int *)(param_1 + 0x84) != 0) {
    *(uint32_t *)(param_1 + 0x88) = *(uint32_t *)(param_1 + 0x84);
    *(uint32_t *)(param_1 + 0x8c) = *(uint32_t *)(param_1 + 0x84);
    *(uint32_t *)(param_1 + 0x84) = 0;
    *(uint8_t *)(param_1 + 0x93) = 1;
  }
  return;
}
