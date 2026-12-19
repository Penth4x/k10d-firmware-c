/* @k10d lens_com_check_screen_task_loop @ 0x104870b0
 * name: verified (ROM-verified: Lens Communication Check Screen vtable slot — task loop polling wait_flg)
 * unit: 181_test_mode_init
 * purpose:
 *   Task loop for class cls_105b2f68 (Lens Communication Check Screen).
 *   Polls wait_flg at +0x60 until bit 0 is set, then calls run_test and sets +0x1a=1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lens_com_check_screen_task_loop(cls_105b2f68 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      eventflag_wai_flg(self->wake_flg, 1, &wake_mask, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->wake_flg, wake_mask);
    } while ((wake_mask & 1) == 0);
    lens_com_check_screen_run_test(raw_self);
    self->done_flag = 1;
  } while( true );
}
