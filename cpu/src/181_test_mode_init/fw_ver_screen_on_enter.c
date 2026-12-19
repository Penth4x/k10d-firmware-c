/* @k10d fw_ver_screen_on_enter @ 0x10486e64
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 3 — on-enter handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 3) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   Sets up display output, dispatches menu display, and starts a 5000ms auto-dismiss timer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b2f20 * fw_ver_screen_on_enter(cls_105b2f20 *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = (int *)get_or_init_singleton_104895da();
  param_1->field_0x54 = (uintptr_t)(piVar1);
  enable_display_output(param_1);
  iVar2 = svc_is_debug_mode_enabled(param_1->field_0x0);
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = 2;
  }
  svc_menu_display_dispatch(param_1->field_0x0,iVar3,iVar2,__frv_reg_unset(7));
  fw_ver_screen_start_timeout(param_1,5000);
  return param_1;
}
