/* @k10d invoke_virtual_slot_two_1039fd58 @ 0x1039fd58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_two_1039fd58(cls_1056ac8c *param_1,uint32_t param_2,uint32_t param_3)

{
  int obj;
  int iVar1;
  
  obj = param_1->field_0x2c;            /* a pointer to the sub-object, not the sub-object */
  iVar1 = *(int *)obj;
  (((vtbl_entry*)(iVar1))[2].fn)(obj + (int)((vtbl_entry*)(iVar1))[2].adj,param_2,param_3);
  return;
}
