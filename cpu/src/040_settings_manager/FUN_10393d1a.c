/* @k10d FUN_10393d1a @ 0x10393d1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 040_settings_manager (address-natural: after dispatch_mode_change_event_10393c10 0x10393c10)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10393d1a(int param_1,int *param_2)

{
  if ((*param_2 == 5) && (*(char *)(param_1 + 0x72) != '\0')) {
    *(uint8_t *)(param_1 + 0x7c) = 1;
  }
  return;
}
