/* @k10d FUN_104e6a08 @ 0x104e6a08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_object_state_flags_104e6974 0x104e6974)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104e6a08(int param_1)

{
  return (**(ushort **)(param_1 + 0xc) & 0x8000) != 0;
}
