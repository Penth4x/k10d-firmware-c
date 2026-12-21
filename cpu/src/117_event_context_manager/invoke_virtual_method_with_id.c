/* @k10d invoke_virtual_method_with_id @ 0x10432d9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "img_pipeline_subsys_mgr.h"

void invoke_virtual_method_with_id(uint32_t param_x0)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(uintptr_t)img_pipeline_subsys_mgr_get_instance();
  iVar2 = **(int **)(iVar1 + 4);
  (((vtbl_entry*)(iVar2))[8].fn)((int)*(int **)(iVar1 + 4) + (int)((vtbl_entry*)(iVar2))[8].adj,0x150001,0);
  return;
}
