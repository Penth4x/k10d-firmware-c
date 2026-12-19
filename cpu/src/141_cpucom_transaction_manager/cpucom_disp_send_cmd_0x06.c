/* @k10d cpucom_disp_send_cmd_0x06 @ 0x10464812
 * name: verified (ROM-verified: cls_105a7a9c, 9B cmd 0x06, idx 2)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Sends CPUCOM Cmd 0x06 (9-byte command) via cls_105a7a9c.
 *   ROM table 0x105a7a3c = {0x06, 0x09}, idx 2, RTOS evt 0x010a0001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_disp_send_cmd_0x06(int *raw_self,void *arg2,void *arg3)

{
  uint32_t uval1;
  
  uval1 = cpucom_send_transaction(raw_self,(int)arg2,2,arg3,0);
  return uval1;
}
