/* @k10d FUN_10433d00 @ 0x10433d00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 120_sr_menu_driver (address-natural: after read_byte_at_offset_0x16 0x10433cf4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10433d00(int param_1)

{
  return *(uint8_t *)(param_1 + 0x18);
}
