/* @k10d call_virtual_slot_with_arg_five @ 0x1052189a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t call_virtual_slot_with_arg_five(cls_105d7b7c *param_1, uint32_t param_2, uint32_t param_3)

{
  call_helper_on_field_2c_10521922((uint32_t)param_1,param_2,param_3,(uint32_t)*(volatile uint32_t *)0x8001342c);
  (((vtbl_entry*)(param_1->field_0xc))[16].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[16].adj,5);
  return 1;
}
