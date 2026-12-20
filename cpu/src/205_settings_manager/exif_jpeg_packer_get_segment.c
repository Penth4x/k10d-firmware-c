/* @k10d exif_jpeg_packer_get_segment @ 0x1049f752
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_get_hdr_size 0x1049f748)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int exif_jpeg_packer_get_segment(int param_1,int param_2)

{
  return param_1 + 0x40 + param_2 * 0xc;
}
