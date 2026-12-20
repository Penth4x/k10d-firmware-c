/* @k10d rom_info_get_dcf_dir_suffix @ 0x10459360
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 176_key_screen_registry (address-natural: after rom_info_get_dcf_version 0x10459356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t rom_info_get_dcf_dir_suffix(uint32_t param_x0)

{
  return 0x100000a0/*ROM*/;
}
