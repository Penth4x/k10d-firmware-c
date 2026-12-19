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

bool fw_ver_screen_start_timeout(void *raw_self, int timeout_ms)

{
  FwVerScreen *self = (FwVerScreen *)(void *)raw_self;
  bool alloc_success;

  self->timeout_flag = 0;
  alloc_success = check_heap_alloc_success(self->timer_obj, timeout_ms);
  return alloc_success;
}
