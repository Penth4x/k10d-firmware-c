/* @k10d FUN_10410718 @ 0x10410718
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10410718(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  *(uint32_t *)(param_1 + 0xac) = param_2;
  *(uint32_t *)(param_1 + 0xb0) = param_3;
  *(uint32_t *)(param_1 + 0xb4) = param_4;
  *(uint32_t *)(param_1 + 0xb8) = param_5;
  return;
}
