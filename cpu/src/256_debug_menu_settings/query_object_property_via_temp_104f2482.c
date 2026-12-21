/* @k10d query_object_property_via_temp_104f2482 @ 0x104f2482
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns the result
 *   of a virtual call on that object.
 * summary:
 *   The function calls an unknown initializer, constructs a temporary instance of
 *   cls_105a6eac on the stack, and passes the value at offset 8 of param_1 to
 *   cpucom_status_get_pkt_at. It then invokes virtual slot 3 of the
 *   temporary object with an argument of 4, stores the result, destroys the temporary
 *   object, and returns the result. The specific camera subsystem or data meaning is not
 *   determinable from the provided pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"
#include "console_uart.h"

uint32_t query_object_property_via_temp_104f2482(int param_1)

{
  uint32_t uVar1;
  cls_105a6eac cStack_10;
  
  console_trace_enter_noop(0);
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  uVar1 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 4);
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return uVar1;
}
