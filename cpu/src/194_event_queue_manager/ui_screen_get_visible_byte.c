/* @k10d ui_screen_get_visible_byte @ 0x1049200c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 194_event_queue_manager (address-natural: after ui_screen_get_active_byte 0x10492006)
 * purpose:
 *   Reached from the candidate only through 46 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t ui_screen_get_visible_byte(int param_1)

{
  return *(uint8_t *)(param_1 + 0x1c);
}
