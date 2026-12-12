/* @k10d FUN_1041d578 @ 0x1041d578
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 097_display_spi_state (address-natural: after accumulate_and_flush_sensor_offsets 0x1041d370)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1041d578(int param_1,uint32_t param_2,uint param_3)

{
  if ((param_3 & 4) != 0) {
    *(uint8_t *)(*(int *)(param_1 + 0x74) + 0x2c) = 0;
  }
  if ((param_3 & 1) != 0) {
    *(uint8_t *)(*(int *)(param_1 + 0x74) + 0x2c) = 0;
  }
  return;
}
