/* @k10d query_object_slot_two @ 0x104f2a8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to it, and returns the low 16
 *   bits of a virtual slot-2 call.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d with the value at param_1+8 and the new object, likely
 *   initializing or configuring it. Invokes virtual method slot 2
 *   (cpucom_af_info_get_field) with argument 3, then deletes the object and returns
 *   the lower 16 bits of the result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

uint query_object_slot_two(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),3);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xffff;
}
