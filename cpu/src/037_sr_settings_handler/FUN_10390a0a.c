/* @k10d FUN_10390a0a @ 0x10390a0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 037_sr_settings_handler (address-natural: after empty_stub_10390a08 0x10390a08)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10390a0a(int param_1)

{
  *(uint8_t *)(param_1 + 0x5d) = 0;
  *(uint8_t *)(param_1 + 0x5e) = 0;
  return;
}
