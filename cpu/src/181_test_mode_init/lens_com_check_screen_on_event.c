/* @k10d lens_com_check_screen_on_event @ 0x10487028
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot 2 — event handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 2) for class cls_105b2f68 (Lens Communication Check Screen).
 *   If param_2==2 and +0x68 non-zero, returns NULL. If param_2==1, sets +0x31=1 and calls cancel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"
#include "lens_rom_ui.h"

cls_105b2f68 * lens_com_check_screen_on_event(cls_105b2f68 *raw_self, int event_type)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

  if (event_type == 2) {
    if (self->done_flag != '\0') {
      raw_self = (cls_105b2f68 *)0x0;
    }
  }
  else if (event_type == 1) {
    self->exit_flag = 1;
    svc_lens_comm_check_cancel((ServiceCtrl *)(uintptr_t)(self->svc_ctx));
  }
  return raw_self;
}
