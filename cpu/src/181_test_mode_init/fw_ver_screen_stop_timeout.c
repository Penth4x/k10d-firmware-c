/* @k10d fw_ver_screen_stop_timeout @ 0x10486efe
 * name: verified (ROM-verified: Firmware Version Splash Screen helper — clears +0x58 and stops timer)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears the byte at offset +0x58 and stops the timer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void fw_ver_screen_stop_timeout(int raw_self)

{
  FwVerScreen *self = (FwVerScreen *)(void *)raw_self;

  self->timeout_flag = 0;
  check_kernel_object_id_valid(self->timer_obj);
}
