/* @k10d FUN_104a7e12 @ 0x104a7e12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 206_settings_registry (address-natural: after dispatch_by_param_range 0x104a7dac)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool exif_ifd_tag_factory_is_makernote_tag(uint32_t param_1,int param_2)

{
  return param_2 == 0x927c;
}
