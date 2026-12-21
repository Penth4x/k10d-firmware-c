/* @k10d divide_result_by_field_0x30 @ 0x104b6bba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint script_parser_ms_to_ticks(int param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  if (*(uint *)(param_1 + 0x30) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = uVar1 / *(uint *)(param_1 + 0x30);
  }
  return uVar1;
}
