/* @k10d query_object_byte_property_104f20a2 @ 0x104f20a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns a byte from
 *   a virtual call.
 * summary:
 *   The function allocates a temporary instance of cls_105a6d8c on the stack. It calls
 *   cpucom_status_get_pkt_b with the value at offset 8 of param_1 and the new object. It
 *   then invokes virtual slot 2 of the object (cpucom_body_status_get_field) with
 *   argument 0x31, masks the result to a byte, and deletes the temporary object before
 *   returning the value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

uint query_object_byte_property_104f20a2(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x31);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}
