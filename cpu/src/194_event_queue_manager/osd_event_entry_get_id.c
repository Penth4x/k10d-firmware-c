/* @k10d osd_event_entry_get_id @ 0x10491dd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 194_event_queue_manager (address-natural: after set_single_word_field 0x10491dce)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t osd_event_entry_get_id(uint32_t *param_1)

{
  return *param_1;
}
