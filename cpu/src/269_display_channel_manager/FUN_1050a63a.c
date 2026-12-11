/* @k10d FUN_1050a63a @ 0x1050a63a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 269_display_channel_manager (address-natural: after send_grid_data_in_blocks 0x1050a058)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1050a63a(int param_1)

{
  return (uint)*(ushort *)(param_1 + 0x14) * (uint)*(ushort *)(param_1 + 0x18) +
         *(int *)(param_1 + 4) + (uint)*(ushort *)(param_1 + 0x16);
}
