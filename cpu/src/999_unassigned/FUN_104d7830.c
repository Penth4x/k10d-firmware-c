/* @k10d FUN_104d7830 @ 0x104d7830
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 999_unassigned (address-natural: after write_byte_at_offset_0xc 0x104d782a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_104d7830(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc);
}
