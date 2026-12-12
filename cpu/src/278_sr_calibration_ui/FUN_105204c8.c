/* @k10d FUN_105204c8 @ 0x105204c8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after query_object_slot_three_1052049a 0x1052049a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_105204c8(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  return;
}
