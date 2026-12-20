/* @k10d clamp_value_to_signed_byte @ 0x104f32aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Computes a value via a virtual call and clamps it to the signed 8-bit range.
 * summary:
 *   Creates a temporary object on the stack, passes a pointer from param_1+8 to
 *   cpucom_status_get_pkt_s, then calls virtual slot 2
 *   (cpucom_temp_pkt_get_field) with argument 0. If the result is greater than 0x7f, it
 *   subtracts 0x100 to wrap it into the negative signed byte range. The temporary object is
 *   then deleted before returning the clamped value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_status_channel.h"

int clamp_value_to_signed_byte(int param_1)

{
  int iVar1;
  cls_105a6f3c cStack_10;
  
  cpucom_temp_pkt_new((CpucomTempPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_s((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_temp_pkt_get_field((CpucomTempPkt *)(uintptr_t)(&cStack_10), 0);
  if (0x7f < iVar1) {
    iVar1 = iVar1 + -0x100;
  }
  cpucom_temp_pkt_delete((CpucomTempPkt *)(uintptr_t)(&cStack_10), 2);
  return iVar1;
}
