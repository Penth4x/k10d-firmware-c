/* @k10d FUN_104605a8 @ 0x104605a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after read_byte_and_mask_1046059c 0x1046059c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104605a8(int param_1,int param_2,byte param_3)

{
  return (*(byte *)(param_1 + 4 + param_2) & param_3) != 0;
}
