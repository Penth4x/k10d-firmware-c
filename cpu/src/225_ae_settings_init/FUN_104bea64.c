/* @k10d FUN_104bea64 @ 0x104bea64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 225_ae_settings_init (address-natural: after clear_byte_at_offset_0x1d 0x104bea5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104bea64(int param_1)

{
  *(uint8_t *)(param_1 + 0x1d) = 1;
  return;
}
