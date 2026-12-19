/* @k10d cpucom_status_request_pkt @ 0x1045e82c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes its three arguments unchanged to cpucom_status_send_request and
 *   returns the result.
 * summary:
 *   This is a thin wrapper that calls cpucom_status_send_request with param_1,
 *   param_2, and param_3, then returns the callee's return value. No local state, side
 *   effects, or camera-specific behavior are visible in this function itself. The actual
 *   role depends entirely on the unnamed callee cpucom_status_send_request,
 *   which is not described.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_status_request_pkt(int param_1,void *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = cpucom_status_send_request(param_1,param_2,param_3);
  return iVar1;
}
