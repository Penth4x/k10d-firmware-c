/* @k10d FUN_103e9562 @ 0x103e9562
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 084_settings_ui_manager (address-natural: after get_setting_index_by_id_103e94f8 0x103e94f8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103e9562(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x62;
  return 0x62;
}
