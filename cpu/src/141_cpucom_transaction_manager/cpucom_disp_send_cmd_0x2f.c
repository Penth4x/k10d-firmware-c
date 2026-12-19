/* @k10d cpucom_disp_send_cmd_0x2f @ 0x1046483e
 * name: verified (ROM-verified: cls_105a7a9c, variable sub-cmd 0x2f via len table 0x105a7a48, idx 3)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Sends CPUCOM Cmd 0x2f (variable-length sub-command) via cls_105a7a9c.
 *   ROM table 0x105a7a3c = {0x2f, 0xff}, idx 3, len from 0x105a7a48, RTOS evt 0x010a0001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_disp_send_cmd_0x2f(int *raw_self,void *arg2,uint arg3,void *arg4)

{
  uint32_t uval1;
  
  uval1 = cpucom_send_transaction(raw_self,(int)arg2,3,arg4,arg3);
  return uval1;
}
