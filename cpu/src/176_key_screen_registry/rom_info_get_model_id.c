/* @k10d rom_info_get_model_id @ 0x10459318
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_model_id(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rom_info_get_model_id()
{
  return *(uint16_t *)0x1000006a;
}
