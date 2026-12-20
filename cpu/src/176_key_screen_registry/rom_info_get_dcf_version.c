/* @k10d rom_info_get_dcf_version @ 0x10459356
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 176_key_screen_registry (address-natural: after rom_info_get_device_type 0x1045934e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t rom_info_get_dcf_version(uint32_t param_x0)

{
  return (*(volatile uint16_t *)0x1000009e);
}
