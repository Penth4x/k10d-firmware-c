/* @k10d ptr_vec_riter_post_inc @ 0x1045cdc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ptr_vec_riter_post_inc(uint32_t *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  ptr_vec_riter_inc(param_2);
  *param_1 = uVar1;
  return;
}
