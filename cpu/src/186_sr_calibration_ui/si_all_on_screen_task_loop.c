/* @k10d si_all_on_screen_task_loop @ 0x1048a8ba
 * name: verified (ROM-verified: cls_105b3a84, vtable[5], task loop)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Main task loop for the SI_ALL_ON Superimpose Screen.
 *   Loops until a polled bit is set, then calls si_all_on_screen_run_test and sets +0x1a = 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void si_all_on_screen_task_loop(cls_105b3a84 *param_1)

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
    si_all_on_screen_run_test(param_1);
    *done_ptr = 1;
  } while (true);
}
