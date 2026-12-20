/* @k10d nv_settings_block_base_delete @ 0x10483478
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_block_base_delete(cls_105ab830 *param_1, uint param_2)

{
  if ((param_1 != (cls_105ab830 *)0x0) && (param_1->field_0x0 = (uint32_t)&DAT_105ab830/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}
