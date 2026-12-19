/* @k10d release_aging_screen_task_loop @ 0x10489c44
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen task loop, waits on wake_flg +0x60 bit 1)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Task loop for cls_105b3928 (ReleaseAgingScreen). Waits on wake_flg +0x60 bit 1,
 *   runs the release aging test, sets done_flag +0x68 = 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void release_aging_screen_task_loop(cls_105b3928 *param_1)

{
  uint wake_flg;
  uint32_t *wake_ptr = si_all_on_screen_get_wake_flg((void *)param_1);
  uint8_t *done_ptr = si_all_on_screen_get_done_flag((void *)param_1);

  wake_flg = 0;
  do {
    do {
      eventflag_wai_flg(wake_ptr, 1, &wake_flg, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(wake_ptr, wake_flg);
    } while ((wake_flg & 1) == 0);
    release_aging_screen_run(param_1);
    *done_ptr = 1;
  } while (true);
}
