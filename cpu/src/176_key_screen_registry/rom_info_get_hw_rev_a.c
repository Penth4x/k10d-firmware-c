/* @k10d rom_info_get_hw_rev_a @ 0x10459322
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_hw_rev_a(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rom_info_get_hw_rev_a()
{
  return *(uint16_t *)0x1000006c;
}
