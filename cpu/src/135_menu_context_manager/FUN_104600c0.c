/* @k10d FUN_104600c0 @ 0x104600c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after read_masked_byte_at_offset_104600b4 0x104600b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104600c0(int param_1,int param_2,byte param_3)

{
  return (*(byte *)(param_1 + 4 + param_2) & param_3) != 0;
}
