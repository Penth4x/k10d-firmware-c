/* @k10d ui_screen_set_record @ 0x10491ec8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 194_event_queue_manager (address-natural: after osd_event_entry_destroy 0x10491e8e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_event_mgr.h"
void ui_screen_set_record(uint32_t *param_1,uint32_t param_2)

{
  param_1[2] = 1;
  *param_1 = param_2;
  return;
}
