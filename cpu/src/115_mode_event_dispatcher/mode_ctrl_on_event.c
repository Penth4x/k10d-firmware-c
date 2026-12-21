/* @k10d mode_ctrl_on_event @ 0x10430532
 * name: verified (structural evidence: d313: decompile switch; registered in the settings manager's listener table for 'H' and 'B' (snapshot of 0x8054d7bc+0x1ac))
 * unit: 115_mode_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Mode controller event handler: 0x10002/3 set flag bits 2/4, 0xa0009 ('H' status) and
 *   0xa000b ('B' status) handlers, 0x50000/0xd000x/0xe0001 transitions.
 * summary:
 *   VERIFIED: d313: decompile switch; registered in the settings manager's listener table
 *   for 'H' and 'B' (snapshot of 0x8054d7bc+0x1ac)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "console_uart.h"
#include "event_ctx_mgr_ops.h"
/* WARNING: Instruction at (ram,0x10430548) overlaps instruction at (ram,0x10430546)
    */

uint32_t mode_ctrl_on_event(int param_1,int param_2,uint32_t *param_3)

{
  int iVar1;
  void *pvVar2;
  
  if (param_2 == 0xa0009) {
    ecm_mode_ctrl_on_status_h_10432030(param_1);
  }
  else if (param_2 < 0xa000a) {
    if (param_2 == 0x10001) {
      pvVar2 = (void *)param_3[4];
      console_printf(&DAT_1059f180/*ROM*/,(void *)*param_3,(char *)(uint)*(byte *)(param_3 + 3),pvVar2);
      console_printf(&DAT_1059f1b4/*ROM*/,(char *)(uint)*(byte *)(param_3 + 1),(void *)param_3[2],pvVar2);
    }
    else if (param_2 == 0x10002) {
      /* B-15 FIX (d329): the original 0x10002 and 0x10003 cases set DIFFERENT flag bits (asm
       * 0x104305bc: bra:d with delay-slot ldi #0x2,r5 -> set_flg bit 0x2; 0x104305c0: ldi #0x4,r5
       * -> bit 0x4). The decompiler merged both cases into one arm setting only 0x4, losing the 0x2
       * case. The waiter (ecm_check_bit2_of_field_at_offset_0x7c) OR-waits on mask 0x6 and discriminates
       * on which bit (returns (flgptn & 4)==0), so the two events steer different downstream paths. */
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x2);
    }
    else if (param_2 == 0x10003) {
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x4);
    }
    else if (param_2 == 0x50000) {
      mode_ctrl_process_event(param_1,param_3);
    }
  }
  else if (param_2 == 0xd0002) {
    iVar1 = ecm_check_two_byte_flags_clear(param_1);
    if (iVar1 != 0) {
      ecm_set_flag_and_call_two_helpers_10432c64(param_1);
    }
  }
  else if (param_2 < 0xd0003) {
    if (param_2 == 0xa000b) {
      ecm_mode_ctrl_on_status_b(param_1);
      if (*(char *)(param_1 + 0xa4) != '\0') {
        process_mode_setting_updates(*(uint32_t *)(param_1 + 0x30),0);
      }
    }
    else if (param_2 == 0xd0001) {
      ecm_mode_ctrl_on_status_h_104329b0(param_1,param_3);
    }
  }
  else if (param_2 == 0xd0004) {
    ecm_ec_post_evt_0x10(param_1);
  }
  else if ((param_2 == 0xe0001) && (param_3 == (uint32_t *)0x1)) {
    ecm_mode_ctrl_on_status_h_104329b0(param_1,(void *)0x2);
  }
  return 1;
}
