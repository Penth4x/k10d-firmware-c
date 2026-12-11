/* @k10d FUN_10517f70 @ 0x10517f70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 274_ae_param_manager (address-natural: after init_object_with_pointer_and_virtual_call 0x10517f32)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10517f70(int param_1)

{
  return **(uint32_t **)(param_1 + 0x20);
}
