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

void fw_ver_screen_on_timeout(int param_1)

{
  uint8_t *timeout_flag = fw_ver_screen_get_timeout_flag((void *)param_1);
  *timeout_flag = 1;
}
