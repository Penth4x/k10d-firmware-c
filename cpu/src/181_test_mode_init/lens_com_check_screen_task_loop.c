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

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lens_com_check_screen_task_loop(cls_105b2f68 *param_1)

{
  uint uStack_c;
  
  uStack_c = 0;
  do {
    do {
      eventflag_wai_flg(&((uint32_t *)&(param_1->field_0x60))[0],1,&uStack_c,_DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(&param_1->field_0x60,uStack_c);
    } while ((uStack_c & 1) == 0);
    lens_com_check_screen_run_test(param_1);
    param_1->field_0x68 = 1;
  } while( true );
}
