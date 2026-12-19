/* @k10d cpucom_disp_dispatch_cmd_0x07 @ 0x10464908
 * name: verified (ROM-verified: cls_105a7a9c, matches unsolicited cmd 0x07 from 0x105a7a44, signals +0x34 bit 2)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Matches command byte param_2 against the unsolicited CPUCOM Cmd 0x07 at ROM 0x105a7a44.
 *   Signals event flag bit 2 at offset +0x34. Returns match index (0 or 1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

char cpucom_disp_dispatch_cmd_0x07(int param_1,char param_2)

{
  /* Match against 1-entry ROM table at 0x105a7a44 (= 0x07). Returns 0 on match, 1 on NO match. */
  char match = (param_2 == *(char *)(0x105a7a44/*ROM*/)) ? 0 : 1;
  
  /* Signal event flag bit 2 at +0x34 */
  set_flg_obj(cpucom_get_event_flg(param_1), 0x2);
  return match;
}

