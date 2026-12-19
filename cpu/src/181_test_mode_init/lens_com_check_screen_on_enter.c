/* @k10d lens_com_check_screen_on_enter @ 0x1048705e
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot 3 — on-enter handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 3) for class cls_105b2f68 (Lens Communication Check Screen).
 *   Sets fields, enables display output, clears +0x68, and sets wait_flg bit 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

cls_105b2f68 * lens_com_check_screen_on_enter(cls_105b2f68 *param_1)

{
  set_two_fields_to_four((int)param_1);
  enable_display_output(param_1);
  uint8_t *done_flag = si_all_on_screen_get_done_flag((void *)param_1);
  uint32_t *wake_flg = si_all_on_screen_get_wake_flg((void *)param_1);
  *done_flag = 0;
  set_flg_obj(wake_flg, 0x1);
  return param_1;
}
