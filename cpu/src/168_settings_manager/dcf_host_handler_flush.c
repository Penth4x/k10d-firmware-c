/* @k10d dcf_host_handler_flush @ 0x1047cc20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_host_handler_flush(cls_105aaa50 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x28;
  (((vtbl_entry*)(iVar1))[10].fn)((int)param_1->field_0x28 + (int)((vtbl_entry*)(iVar1))[10].adj);
  return;
}
