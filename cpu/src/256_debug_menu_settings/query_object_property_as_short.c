/* @k10d query_object_property_as_short @ 0x104f20ee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a field from param_1, and
 *   returns a 16-bit result.
 * summary:
 *   The function allocates a stack object via cpucom_body_status_new. It calls
 *   cpucom_status_get_pkt_b with a pointer from param_1+8 and the new object. It then
 *   invokes virtual slot 2 (cpucom_body_status_get_field) on the object with argument
 *   10, deletes the object, and returns the lower 16 bits of the result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

uint query_object_property_as_short(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 10);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xffff;
}
