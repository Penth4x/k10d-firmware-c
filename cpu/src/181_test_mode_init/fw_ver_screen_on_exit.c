/* @k10d fw_ver_screen_on_exit @ 0x10486eb0
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 4 — on-exit handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 4) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   Calls four helpers in sequence: stop_timeout, set_fields, trigger_cal_transfer, call_helper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fw_ver_screen_on_exit(cls_105b2f20 *raw_self)

{
  fw_ver_screen_stop_timeout((uint32_t)raw_self);
  set_two_fields_to_four((int)raw_self);
  trigger_sr_cal_transfer_104867c0((int)raw_self);
  call_helper_with_second_field_104867ae((int)raw_self);
  return;
}
