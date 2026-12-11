/* @k10d FUN_104e048a @ 0x104e048a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after get_field_at_offset_0x18 0x104e0480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e048a(int param_1)

{
  return *(uint32_t *)(param_1 + 0x1c);
}
