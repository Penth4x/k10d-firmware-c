/* @k10d cond_store_field_0xc_104b3fac @ 0x104b3fac
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 0xc of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+0xc); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cond_store_field_0xc_104b3fac(uint32_t param_1,uint32_t param_2)
{
  if (param_2 != 0) {
    *(uint32_t *)(param_1 + 0xc) = param_2;
    return 1;
  }
  return 0;
}
