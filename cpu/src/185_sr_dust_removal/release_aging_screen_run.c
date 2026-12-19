/* @k10d release_aging_screen_run @ 0x10489c8e
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen run, runs svc_menu_release_aging_loop + polls exit_flag +0x31)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Runs the release aging test for cls_105b3928. Clears exit_flag +0x31, runs
 *   svc_menu_release_aging_loop((ServiceCtrl *)(uintptr_t)(svc), infinite ? 0 : 100, 1), polls volatile exit_flag until non-zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"
#include "lens_rom_ui.h"

uint32_t * release_aging_screen_run(cls_105b3928 *raw_self)

{
  ReleaseAgingScreen *self = (ReleaseAgingScreen *)(void *)raw_self;
  char exit_state;
  uint32_t timeout;

  self->base.exit_flag = 0;
  timeout = 100;
  if (self->fast_mode != 0) {
    timeout = 0;
  }
  svc_menu_release_aging_loop((ServiceCtrl *)(uintptr_t)((int)(self->base.svc_ctx)), (uint8_t *)(timeout), (int)(1), (uint8_t *)__frv_reg_unset(7));
  exit_state = self->base.exit_flag;
  while (exit_state == '\0') {
    check_kernel_call_success_10459fea(0x1);
    exit_state = self->base.exit_flag;
  }
  return (uint32_t *)(void *)raw_self;
}
