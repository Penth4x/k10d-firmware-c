/* @k10d FUN_103cce1c @ 0x103cce1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 065_settings_ui_manager (address-natural: after get_setting_index_by_id_103ccdb2 0x103ccdb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103cce1c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x45;
  return 0x45;
}
