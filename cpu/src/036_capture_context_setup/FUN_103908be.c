/* @k10d FUN_103908be @ 0x103908be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 036_capture_context_setup (address-natural: after check_mode_transition_allowed 0x10390838)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103908be(int param_1)

{
  return *(uint32_t *)(param_1 + 0x3c);
}
