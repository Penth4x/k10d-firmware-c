/* @k10d check_class_method_result @ 0x104f2bc2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a temporary object and returns whether its result equals 1.
 * summary:
 *   Constructs a temporary cls_105a6b04 object on the stack, passes the value at param_1+8
 *   to cpucom_status_get_pkt_d, then calls virtual slot 2
 *   (cpucom_af_info_get_field) with argument 7. The temporary object is destroyed,
 *   and the function returns true if the virtual call returned 1. The specific subsystem
 *   role of the class or the meaning of argument 7 is not determinable from the provided
 *   information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

bool check_class_method_result(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),7);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}
