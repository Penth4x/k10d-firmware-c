/* @k10d FUN_104b687e @ 0x104b687e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 218_config_parser (address-natural: after clamp_value_to_max_5000 0x104b6856)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t script_parser_get_tick_ms(int param_1)

{
  return *(uint32_t *)(param_1 + 0x30);
}
