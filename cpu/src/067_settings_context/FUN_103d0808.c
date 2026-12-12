/* @k10d FUN_103d0808 @ 0x103d0808
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 067_settings_context (address-natural: after set_mode_and_timeout_value_103d0770 0x103d0770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_103d0808(int param_1,int param_2)

{
  if (param_2 == 0xb) {
    *(uint8_t *)(param_1 + 0x22) = 0x8c;
    param_1 = 0;
  }
  return param_1;
}
