/* @k10d FUN_104b5c4e @ 0x104b5c4e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 217_error_display_handler (address-natural: after set_shutter_trigger_state 0x104b5c18)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void script_parser_set_buffer(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  *(uint32_t *)(param_1 + 0xc) = param_3;
  return;
}
