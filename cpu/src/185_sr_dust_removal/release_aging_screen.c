/* ---------------------------------------------------------------------------
 * release_aging_screen.c — ReleaseAgingScreen — Release aging test task screen (Unit 185)
 *
 * Methods (in ROM address order):
 *   release_aging_screen_task_loop @ 0x10489c44
 *   release_aging_screen_run       @ 0x10489c8e
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "release_aging_screen.h"

/* @k10d release_aging_screen_task_loop @ 0x10489c44
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen task loop, waits on wake_flg +0x60 bit 1)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Task loop for cls_105b3928 (ReleaseAgingScreen). Waits on wake_flg +0x60 bit 1,
 *   runs the release aging test, sets done_flag +0x68 = 1.
 * @end */
void release_aging_screen_task_loop(ReleaseAgingScreen *self)

{
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      eventflag_wai_flg(self->base.wake_flg, 1, &wake_mask, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->base.wake_flg, wake_mask);
    } while ((wake_mask & 1) == 0);
    release_aging_screen_run(self);
    self->base.done_flag = 1;
  } while (true);
}

/* @k10d release_aging_screen_run @ 0x10489c8e
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen run, runs svc_menu_release_aging_loop + polls exit_flag +0x31)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Runs the release aging test for cls_105b3928. Clears exit_flag +0x31, runs
 *   svc_menu_release_aging_loop(svc, infinite ? 0 : 100, 1), polls volatile exit_flag until non-zero.
 * @end */
uint32_t * release_aging_screen_run(ReleaseAgingScreen *self)

{
  char exit_state;
  uint32_t timeout;

  self->base.exit_flag = 0;
  timeout = 100;
  if (self->fast_mode != 0) {
    timeout = 0;
  }
  svc_menu_release_aging_loop(self->base.svc_ctx, (uint8_t *)(timeout), (int)(1), (uint8_t *)__frv_reg_unset(7));
  exit_state = self->base.exit_flag;
  while (exit_state == '\0') {
    check_kernel_call_success_10459fea(0x1);
    exit_state = self->base.exit_flag;
  }
  return (uint32_t *)(void *)self;
}
