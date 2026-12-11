/* @k10d FUN_104d8aca @ 0x104d8aca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 246_debug_menu_settings (address-natural: after initialize_struct_with_subobjects 0x104d8a56)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d8aca(int param_1)

{
  return *(uint32_t *)(param_1 + 0xcc);
}
