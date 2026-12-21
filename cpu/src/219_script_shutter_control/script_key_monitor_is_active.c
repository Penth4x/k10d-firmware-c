/* @k10d FUN_104b73c6 @ 0x104b73c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 219_script_shutter_control (address-natural: after clear_byte_at_offset_0x40 0x104b73be)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t script_key_monitor_is_active(int param_1)

{
  return *(uint8_t *)(param_1 + 0x40);
}
