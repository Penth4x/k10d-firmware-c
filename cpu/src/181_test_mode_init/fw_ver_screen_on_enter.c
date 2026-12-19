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
#include "service_ctrl.h"
#include "lens_rom_ui.h"

cls_105b2f20 * fw_ver_screen_on_enter(cls_105b2f20 *raw_self)

{
  FwVerScreen *self = (FwVerScreen *)(void *)raw_self;
  int *konami_obj;
  int debug_mode;
  int dispatch_param;

  konami_obj = (int *)get_or_init_singleton_104895da();
  self->konami_seq = (uintptr_t)(konami_obj);
  enable_display_output(raw_self);
  debug_mode = svc_is_debug_mode_enabled((ServiceCtrl *)(uintptr_t)(self->svc_ctx));
  if (debug_mode == 0) {
    dispatch_param = 0;
  } else {
    dispatch_param = 2;
  }
  svc_menu_display_dispatch((ServiceCtrl *)(uintptr_t)(self->svc_ctx), dispatch_param, debug_mode, __frv_reg_unset(7));
  fw_ver_screen_start_timeout(raw_self, 5000);
  return raw_self;
}
