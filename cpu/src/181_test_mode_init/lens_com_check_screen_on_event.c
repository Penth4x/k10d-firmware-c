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
#include "lens_rom_ui.h"

cls_105b2f68 * lens_com_check_screen_on_event(cls_105b2f68 *param_1,int param_2)

{
  if (param_2 == 2) {
    uint8_t *done_flag = si_all_on_screen_get_done_flag((void *)param_1);
    if (*done_flag != '\0') {
      param_1 = (cls_105b2f68 *)0x0;
    }
  }
  else if (param_2 == 1) {
    volatile uint8_t *exit_flag = si_all_on_screen_get_exit_flag((void *)param_1);
    *exit_flag = 1;
    svc_lens_comm_check_cancel(param_1->field_0x0);
  }
  return param_1;
}
