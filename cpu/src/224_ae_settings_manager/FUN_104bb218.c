/* @k10d FUN_104bb218 @ 0x104bb218
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after free_if_flag_set_104bb1c2 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104bb218(int param_1)

{
  return *(uint8_t *)(param_1 + 6);
}
