/* @k10d cond_store_indexed_f10_104b3fbc @ 0x104b3fbc
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f10_104b3fbc(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cond_store_indexed_f10_104b3fbc(uint32_t param_1,uint32_t param_2,uint32_t param_3)
{
  if (param_3 == 0) return 0;
  if (param_2 >= *(uint8_t *)param_1) return 0;
  *(uint32_t *)(*(uint32_t *)(param_1 + 0x10) + param_2 * 4) = param_3;
  return 1;
}
