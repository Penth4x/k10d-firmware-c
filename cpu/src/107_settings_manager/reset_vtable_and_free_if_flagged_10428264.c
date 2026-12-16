/* @k10d reset_vtable_and_free_if_flagged_10428264 @ 0x10428264
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void reset_vtable_and_free_if_flagged_10428264(cls_1059e4e0 *param_1, uint param_2)

{
  if ((param_1 != (cls_1059e4e0 *)0x0) && (param_1->field_0x0 = (uint32_t)&DAT_1059e4e0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}
