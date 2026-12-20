/* @k10d rom_info_get_model_name @ 0x10459346
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_model_name(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rom_info_get_model_name()
{
  return 0x1000008a;
}
