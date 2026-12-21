/* @k10d set_flag_if_check_passes_104b756a @ 0x104b756a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t script_shutter_ctrl_on_event(cls_105b8a04 *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  
  if ((param_2 == 0x1000000) && (iVar1 = script_shutter_ctrl_code_to_flag((int)param_1,param_3), iVar1 != 0)) {
    set_flg_obj((void *)&param_1->field_0x4, iVar1);
  }
  return 0;
}
