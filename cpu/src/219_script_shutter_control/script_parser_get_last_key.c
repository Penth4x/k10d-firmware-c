/* @k10d FUN_104b6bb4 @ 0x104b6bb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 219_script_shutter_control (address-natural: after parse_and_mask_hex_string 0x104b6ad8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t script_parser_get_last_key(int param_1)

{
  return *(uint32_t *)(param_1 + 0x1c);
}
