/* @k10d chain_two_helper_calls_10495db2 @ 0x10495db2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helpers in sequence, passing the first result as the second argument to the
 *   next.
 * summary:
 *   Takes param_1 plus three additional register arguments (r5-r7) and calls
 *   allocate_and_init_object_104962ea with all four. The return value is then passed as the
 *   second argument to allocate_and_init_object_104962b8 along with the original param_1,
 *   and that result is returned. Both callees are unnamed, so the specific subsystem role
 *   cannot be determined from this wrapper alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int chain_two_helper_calls_10495db2(void *reg_r4)

{
  int first_alloc_ret;
  int reg_r5;
  uint32_t reg_r6;
  uint32_t reg_r7;

  /* asm: delay-slot mov r4,r8 → 1st arg is r8, not reg_r4;
     r5/r6/r7 are the caller's register args (undeclared in C) */
  first_alloc_ret = allocate_and_init_object_104962ea(reg_r4, reg_r5, reg_r6, reg_r7);

  /* asm: mov r4,r5 → 1st arg is r5, not reg_r4;
     r5 is whatever the first callee left (V1 in r4 was overwritten) */
  first_alloc_ret = allocate_and_init_object_104962b8(reg_r4, first_alloc_ret);

  return first_alloc_ret;
}
