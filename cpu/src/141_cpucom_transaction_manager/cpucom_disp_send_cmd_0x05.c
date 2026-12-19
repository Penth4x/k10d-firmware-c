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

uint32_t cpucom_disp_send_cmd_0x05(int *raw_self,void *arg2,void *arg3)

{
  uint32_t uval1;
  
  uval1 = cpucom_send_transaction(raw_self,(int)arg2,0,arg3,0);
  return uval1;
}
