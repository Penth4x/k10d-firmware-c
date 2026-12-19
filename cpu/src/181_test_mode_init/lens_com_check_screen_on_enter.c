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

cls_105b2f68 * lens_com_check_screen_on_enter(cls_105b2f68 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

  set_two_fields_to_four((int)raw_self);
  enable_display_output(raw_self);
  self->done_flag = 0;
  set_flg_obj(self->wake_flg, 0x1);
  return raw_self;
}
