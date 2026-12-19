/* @k10d fw_ver_screen_start_timeout @ 0x10486ee4
 * name: verified (ROM-verified: Firmware Version Splash Screen helper — clears +0x58 and starts timer)
 * unit: 181_test_mode_init
 * purpose:
 *   Clears the byte at offset +0x58 and starts a timer with the given ms delay.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

bool fw_ver_screen_start_timeout(void *param_1,int param_2)

{
  bool bVar1;
  uint8_t *timeout_flag = fw_ver_screen_get_timeout_flag(param_1);
  int *timer_obj = fw_ver_screen_get_timer_obj(param_1);

  *timeout_flag = 0;
  bVar1 = check_heap_alloc_success(timer_obj, param_2);
  return bVar1;
}
