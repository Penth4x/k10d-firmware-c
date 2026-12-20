/* @k10d FUN_104a77ac @ 0x104a77ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after FUN_104a77a0 0x104a77a0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t exif_mem_stream_get_error_flag(int param_1)

{
  return *(uint8_t *)(param_1 + 0xd);
}
