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

void lens_com_check_screen_task_loop(cls_105b2f68 *param_1)

{
  uint uStack_c;
  uint32_t *wake_flg = si_all_on_screen_get_wake_flg((void *)param_1);
  uint8_t *done_flag = si_all_on_screen_get_done_flag((void *)param_1);

  uStack_c = 0;
  do {
    do {
      eventflag_wai_flg(wake_flg, 1, &uStack_c, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(wake_flg, uStack_c);
    } while ((uStack_c & 1) == 0);
    lens_com_check_screen_run_test(param_1);
    *done_flag = 1;
  } while( true );
}
