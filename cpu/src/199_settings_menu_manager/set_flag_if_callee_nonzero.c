/* @k10d set_flag_if_callee_nonzero @ 0x1049475a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_flag_if_callee_nonzero(cls_105d67fc *param_1)

{
  int iVar1;
  
  iVar1 = gui_component_is_visible((int)(param_1)/* B-3: stock r4 = param_1 */);
  if (iVar1 != 0) {
    param_1->field_0x9 = 1;
  }
  return;
}
