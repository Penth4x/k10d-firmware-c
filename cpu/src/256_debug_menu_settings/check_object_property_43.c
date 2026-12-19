/* @k10d check_object_property_43 @ 0x104f1b60
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns whether
 *   virtual slot 2 with arg 0x2b equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6d8c via cpucom_body_status_new. Calls
 *   cpucom_status_get_pkt_b with the value at param_1+8 and the new object. Invokes virtual
 *   method slot 2 (cpucom_body_status_get_field) on the object with argument 0x2b
 *   (43). Deletes the object and returns a boolean indicating if the result was 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

uint check_object_property_43(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return (uint)(iVar1 == 1);
}
