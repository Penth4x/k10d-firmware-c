/* @k10d FUN_104b5c0c @ 0x104b5c0c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 217_error_display_handler (address-natural: after clear_struct_field_at_0x6c 0x104b5c00)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void script_parser_set_timer_flag(int param_1)

{
  *(uint32_t *)(param_1 + 0x6c) = 1;
  return;
}
