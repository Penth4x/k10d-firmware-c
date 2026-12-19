/* @k10d query_object_byte_property_104f2c5a @ 0x104f2c5a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, and returns a
 *   byte from a virtual call.
 * summary:
 *   Allocates a stack object via cpucom_af_info_new. Calls cpucom_status_get_pkt_d with
 *   the value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_af_info_get_field) on the object with argument 0xe, masks the result to a
 *   byte, deletes the object, and returns the byte.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

uint query_object_byte_property_104f2c5a(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0xe);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}
