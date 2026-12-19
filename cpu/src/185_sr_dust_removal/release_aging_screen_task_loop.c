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

void release_aging_screen_task_loop(cls_105b3928 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      eventflag_wai_flg(self->wake_flg, 1, &wake_mask, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->wake_flg, wake_mask);
    } while ((wake_mask & 1) == 0);
    release_aging_screen_run(raw_self);
    self->done_flag = 1;
  } while (true);
}
