/* @k10d nv_settings_mgr_get_block1 @ 0x104836de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_mgr_save_block0 0x10483678)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t nv_settings_mgr_get_block1(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}
