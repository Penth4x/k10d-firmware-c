/* @k10d exif_jpeg_packer_get_hdr_size @ 0x1049f748
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_pack_reencode 0x1049f70a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int exif_jpeg_packer_get_hdr_size(int param_1)

{
  return **(int **)(param_1 + 0x20) + 0xc;
}
