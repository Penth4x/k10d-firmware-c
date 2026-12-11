/* @k10d FUN_104c285c @ 0x104c285c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 228_config_manager (address-natural: after read_byte_at_offset_104c2842 0x104c2842)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104c285c(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + 0x38 + param_2 * 0x38);
}
