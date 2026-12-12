/* @k10d FUN_104606ae @ 0x104606ae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after read_byte_at_offset_10460694 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104606ae(int param_1,uint8_t *param_2)

{
  *param_2 = *(uint8_t *)(param_1 + 4);
  return;
}
