/* @k10d FUN_104a15dc @ 0x104a15dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after init_object_with_pointer_and_vcall_104a159c 0x104a159c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104a15dc(int param_1)

{
  return **(uint32_t **)(param_1 + 0x20);
}
