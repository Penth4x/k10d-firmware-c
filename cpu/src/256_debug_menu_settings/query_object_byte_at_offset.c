/* @k10d query_object_byte_at_offset @ 0x104f1a20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, and returns a
 *   byte from the result.
 * summary:
 *   Allocates a stack object via cpucom_body_status_new. Calls cpucom_status_get_pkt_b with a
 *   pointer derived from param_1+8 and the new object. Calls virtual slot 2
 *   (cpucom_body_status_get_field) on the object with offset 8. Deletes the object
 *   and returns the low byte of the result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

uint query_object_byte_at_offset(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 8);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}
