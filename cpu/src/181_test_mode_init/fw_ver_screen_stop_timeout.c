/* @k10d fw_ver_screen_stop_timeout @ 0x10486efe
 * name: verified (ROM-verified: Firmware Version Splash Screen helper — clears +0x58 and stops timer)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears the byte at offset +0x58 and stops the timer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fw_ver_screen_stop_timeout(int param_1)

{
  *(uint8_t *)(param_1 + 0x58) = 0;
  check_kernel_object_id_valid((int *)(param_1 + 0x4c));
  return;
}
