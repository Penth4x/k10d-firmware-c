/* @k10d playback_catalog_set_busy_flag @ 0x104bea64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 225_ae_settings_init (address-natural: after playback_catalog_clear_busy_flag 0x104bea5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void playback_catalog_set_busy_flag(int param_1)

{
  *(uint8_t *)(param_1 + 0x1d) = 1;
  return;
}
