/* @k10d pef_ifd0_tag_filler_reset @ 0x104a12ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after pef_ifd0_tag_filler_prepare 0x104a1268)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void pef_ifd0_tag_filler_reset(int param_1)

{
  *(uint32_t *)(param_1 + 0x58) = 0;
  return;
}
