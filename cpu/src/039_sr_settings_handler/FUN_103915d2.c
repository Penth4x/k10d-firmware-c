/* @k10d FUN_103915d2 @ 0x103915d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 039_sr_settings_handler (address-natural: after dispatch_virtual_method_on_object_10391578 0x10391578)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103915d2(int param_1)

{
  *(uint8_t *)(param_1 + 0x2c38) = 0;
  return 0;
}
