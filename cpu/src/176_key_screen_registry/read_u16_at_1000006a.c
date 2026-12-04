/* @k10d read_u16_at_1000006a @ 0x10459318
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw read_u16_at_1000006a(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t read_u16_at_1000006a()
{
  return *(uint16_t *)0x1000006a;
}
