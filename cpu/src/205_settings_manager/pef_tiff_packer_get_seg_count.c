/* @k10d pef_tiff_packer_get_seg_count @ 0x104a15f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_get_hdr_size 0x104a15dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t pef_tiff_packer_get_seg_count(void)

{
  return 3;
}
