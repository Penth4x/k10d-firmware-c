/* @k10d pef_tiff_packer_get_segment @ 0x104a15e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_get_hdr_size 0x104a15dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int pef_tiff_packer_get_segment(int param_1,int param_2)

{
  return param_1 + 0x38 + param_2 * 0xc;
}
