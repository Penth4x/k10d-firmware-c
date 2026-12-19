/* @k10d lens_com_check_screen_on_exit @ 0x10487092
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot 4 — on-exit handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 4) for class cls_105b2f68 (Lens Communication Check Screen).
 *   Calls trigger_sr_cal_transfer and call_helper_with_second_field in sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void lens_com_check_screen_on_exit(cls_105b2f68 *raw_self)

{
  trigger_sr_cal_transfer_104867c0((int)raw_self);
  call_helper_with_second_field_104867ae((int)raw_self);
  return;
}
