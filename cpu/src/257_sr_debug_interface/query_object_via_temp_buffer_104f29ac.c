/* @k10d query_object_via_temp_buffer_104f29ac @ 0x104f29ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns a 16-bit
 *   result from a virtual call.
 * summary:
 *   Allocates a stack object of class cls_105a6b04. Calls cpucom_status_get_pkt_d with
 *   the value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_af_info_get_field) on the object with argument 0. Deletes the temporary
 *   object and returns the lower 16 bits of the result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

uint query_object_via_temp_buffer_104f29ac(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xffff;
}
