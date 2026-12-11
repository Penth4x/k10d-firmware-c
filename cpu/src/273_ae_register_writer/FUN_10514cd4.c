/* @k10d FUN_10514cd4 @ 0x10514cd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 273_ae_register_writer (address-natural: after dispatch_event_queue_items 0x105143f8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10514cd4(void)

{
  terminate_task_by_id_100108f0(0xf);
  return;
}
