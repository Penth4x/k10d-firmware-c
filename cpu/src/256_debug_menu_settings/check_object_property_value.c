/* @k10d check_object_property_value @ 0x104f2390
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a parameter, and checks if a
 *   virtual method returns 1.
 * summary:
 *   The function allocates a temporary instance of cls_105a6d8c on the stack. It calls
 *   cpucom_status_get_pkt_b with a value from param_1+8 and the temporary object. It then
 *   invokes virtual slot 2 (cpucom_body_status_get_field) on the temporary object
 *   with argument 0x2d (45). Finally, it deletes the temporary object and returns true if
 *   the virtual method returned 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

bool check_object_property_value(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2d);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return iVar1 == 1;
}
