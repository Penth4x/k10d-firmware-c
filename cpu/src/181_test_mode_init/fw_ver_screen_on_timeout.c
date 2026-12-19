/* @k10d fw_ver_screen_on_timeout @ 0x10486edc
 * name: verified (ROM-verified: Firmware Version Splash Screen timer expire callback)
 * unit: 181_test_mode_init
 * purpose:
 *   Timer expire callback — sets the byte at offset +0x58 to 1 (marks timeout as fired).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void fw_ver_screen_on_timeout(int raw_self)

{
  FwVerScreen *self = (FwVerScreen *)(void *)raw_self;
  self->timeout_flag = 1;
}
