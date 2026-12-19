/* @k10d check_object_property_equals_one @ 0x104f2b74
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns whether a
 *   virtual query equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04, calls cpucom_status_get_pkt_d with the
 *   value at param_1+8 and the new object, then invokes virtual slot 2
 *   (cpucom_af_info_get_field) with argument 6. The result is compared to 1 and
 *   returned as a boolean. The temporary object is destroyed before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

bool check_object_property_equals_one(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),6);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}
