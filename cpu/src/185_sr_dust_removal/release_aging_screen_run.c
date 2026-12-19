/* @k10d release_aging_screen_run @ 0x10489c8e
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen run, runs svc_menu_release_aging_loop + polls exit_flag +0x31)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Runs the release aging test for cls_105b3928. Clears exit_flag +0x31, runs
 *   svc_menu_release_aging_loop(svc, infinite ? 0 : 100, 1), polls volatile exit_flag until non-zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

uint32_t * release_aging_screen_run(cls_105b3928 *_self_p1)

{
  uint32_t *obj = (uint32_t *)(void *)_self_p1;
  volatile uint8_t *exit_flag = si_all_on_screen_get_exit_flag((void *)obj);
  char cVar1;
  uint32_t timeout;

  *exit_flag = 0;
  timeout = 100;
  if (obj[0x1b] != 0) {
    timeout = 0;
  }
  svc_menu_release_aging_loop((int)(*obj), (uint8_t *)(timeout), (int)(1), (uint8_t *)__frv_reg_unset(7));
  cVar1 = *exit_flag;
  while (cVar1 == '\0') {
    check_kernel_call_success_10459fea(0x1);
    cVar1 = *exit_flag;
  }
  return obj;
}
