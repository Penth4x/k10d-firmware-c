/* @k10d empty_stub_1040a020 @ 0x1040a020
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 092_menu_setting_io (address-natural: after get_or_init_sram_block_10409fec 0x10409fec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_1040a020(uint32_t param_x0, uint32_t param_x1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
