/* @k10d FUN_104bcec2 @ 0x104bcec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after read_struct_field_0x2c 0x104bcebc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104bcec2(int param_1)

{
  return *(uint8_t *)(param_1 + 0x30);
}
