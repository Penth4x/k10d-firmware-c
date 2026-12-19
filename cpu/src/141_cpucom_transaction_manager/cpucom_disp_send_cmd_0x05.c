/* @k10d cpucom_disp_send_cmd_0x05 @ 0x104647fe
 * name: verified (ROM-verified: cls_105a7a9c, 61B top-LCD/display frame, idx 0)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Sends CPUCOM Cmd 0x05 (61-byte top-LCD/display frame) via cls_105a7a9c.
 *   ROM table 0x105a7a3c = {0x05, 0x3d}, idx 0, RTOS evt 0x010a0001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_disp_send_cmd_0x05(int *param_1,void *param_2,void *param_3)

{
  uint32_t uVar1;
  
  uVar1 = cpucom_send_transaction(param_1,(int)param_2,0,param_3,0);
  return uVar1;
}
