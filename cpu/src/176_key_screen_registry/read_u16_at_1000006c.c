/* @k10d read_u16_at_1000006c @ 0x10459322
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw read_u16_at_1000006c(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t read_u16_at_1000006c()
{
  return *(uint16_t *)0x1000006c;
}
