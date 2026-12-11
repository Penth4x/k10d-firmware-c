/* @k10d FUN_10494170 @ 0x10494170
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 198_event_dispatch (address-natural: after deactivate_object_and_release_children 0x104940b4)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10494170(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x15) = param_2;
  *(uint8_t *)(param_1 + 9) = 1;
  return;
}
