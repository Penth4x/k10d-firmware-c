/* @k10d FUN_10422d94 @ 0x10422d94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_ctx_ops_b.h"
uint8_t FUN_10422d94(int param_1)

{
  return *(uint8_t *)(param_1 + 0xba);
}
