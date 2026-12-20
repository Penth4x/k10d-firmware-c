/* @k10d rom_info_get_hw_rev_b @ 0x1045932c
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_hw_rev_b(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rom_info_get_hw_rev_b()
{
  return *(uint16_t *)0x1000006e;
}
