/* @k10d exif_tag_filler_base_has_source @ 0x104a29d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 206_settings_registry (address-natural: after exif_tag_filler_base_set_source 0x104a29b0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool exif_tag_filler_base_has_source(int *param_1)

{
  return *param_1 != 0;
}
