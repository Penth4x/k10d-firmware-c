/* @k10d cpucom_disp_send_cmd_0x1f @ 0x10464826
 * name: verified (ROM-verified: cls_105a7a9c, 2B cmd 0x1f, idx 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Sends CPUCOM Cmd 0x1f (2-byte payload) via cls_105a7a9c.
 *   ROM table 0x105a7a3c = {0x1f, 0x02}, idx 1, RTOS evt 0x010a0001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_disp_send_cmd_0x1f(int *param_1,void *param_2,uint8_t param_3,uint8_t param_4)

{
  uint32_t uVar1;
  uint8_t auStack_a[2];
  
  auStack_a[0] = param_3;
  auStack_a[1] = param_4;
  uVar1 = cpucom_send_transaction(param_1,(int)param_2,1,&auStack_a[0],0);
  return uVar1;
}
