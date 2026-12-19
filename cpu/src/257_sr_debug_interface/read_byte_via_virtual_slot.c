/* @k10d read_byte_via_virtual_slot @ 0x104f2ca4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, calls a helper with a field from param_1, then reads one
 *   byte via virtual slot 2.
 * summary:
 *   Allocates a stack object of class cls_105a6b04, passes the value at param_1+8 to
 *   cpucom_status_get_pkt_d along with the object, then invokes virtual method slot 2
 *   (cpucom_af_info_get_field) with offset 8 to retrieve a value. The result is
 *   masked to 8 bits and returned. The temporary object is destroyed before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

uint read_byte_via_virtual_slot(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),8);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}
