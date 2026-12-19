/* @k10d wait_for_flag_at_offset_0x31_10486cd0 @ 0x10486cd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"

uint32_t * wait_for_flag_at_offset_0x31_10486cd0(cls_105b2ed8 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  char cVar1;
  
  *(uint8_t *)((int)param_1 + 0x31) = 0;
  svc_af_pint_offset_monitor((ServiceCtrl *)(uintptr_t)(*param_1));
  cVar1 = *(volatile char *)((int)param_1 + 0x31);
  while (cVar1 == '\0') {
    cVar1 = *(volatile char *)((int)param_1 + 0x31);
  }
  return param_1;
}
