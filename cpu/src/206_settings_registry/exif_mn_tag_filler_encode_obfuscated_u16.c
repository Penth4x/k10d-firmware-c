/* @k10d FUN_104a7076 @ 0x104a7076
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after compute_bitwise_not_offset 0x104a6ffa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
ushort exif_mn_tag_filler_encode_obfuscated_u16(uint32_t param_1,short param_2)

{
  return param_2 + 0x3039U ^ 0xffff;
}
