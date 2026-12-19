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

void si_all_on_screen_task_loop(cls_105b3a84 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      eventflag_wai_flg(self->wake_flg, 1, &wake_mask, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->wake_flg, wake_mask);
    } while ((wake_mask & 1) == 0);
    si_all_on_screen_run_test(raw_self);
    self->done_flag = 1;
  } while (true);
}
