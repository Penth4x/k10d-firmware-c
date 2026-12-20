/* @k10d ui_screen_get_msg_code @ 0x10491edc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 194_event_queue_manager (address-natural: after ui_screen_set_msg_target 0x10491ed6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t ui_screen_get_msg_code(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}
