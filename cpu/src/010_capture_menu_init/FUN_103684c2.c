/* @k10d FUN_103684c2 @ 0x103684c2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 010_capture_menu_init (address-natural: after dispatch_event_by_type_and_code_1036840e 0x1036840e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103684c2(int param_1)

{
  *(uint8_t *)(param_1 + 0x14) = 1;
  return;
}
