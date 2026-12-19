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

char cpucom_disp_dispatch_cmd_0x07(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  char cVar3;
  
  cVar1 = '\0';
  iVar2 = 0;
  do {
    cVar3 = cVar1;
    if (param_2 == *(char *)(iVar2 + 0x105a7a44/*ROM*/)) break;
    iVar2 = iVar2 + 2;
    cVar1 = cVar1 + '\x01';
    cVar3 = '\x01';
  } while (iVar2 < 2);
  set_flg_obj((uint32_t *)(param_1 + 0x34), 0x2);
  return cVar3;
}
