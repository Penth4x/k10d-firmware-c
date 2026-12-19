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

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void si_all_on_screen_task_loop(cls_105b3a84 *param_1)

{
  uint uStack_c;
  
  uStack_c = 0;
  do {
    do {
      eventflag_wai_flg(&((uint32_t *)&(param_1->field_0x60))[0],1,&uStack_c,_DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(&param_1->field_0x60,uStack_c);
    } while ((uStack_c & 1) == 0);
    wait_for_flag_at_offset_0x31_1048a904(param_1);
    param_1->field_0x68 = 1;
  } while( true );
}
