/* @k10d call_two_helpers_on_stack_object @ 0x104f343e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to two helper functions, then deletes it.
 * summary:
 *   Allocates a 16-byte stack object via cpucom_button_status_new. Calls cpucom_status_get_pkt_a
 *   with a value from param_1+8 and the stack object. Calls an unknown function at
 *   0x10460cf2 with the stack object and param_2. Finally destroys the stack object via
 *   cpucom_button_status_delete. The specific roles of the helpers are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_button_status.h"
#include "cpucom_status_channel.h"

void call_two_helpers_on_stack_object(int param_1,void *param_2)

{
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  cpucom_button_status_copy_out((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (void *)(uintptr_t)((int)(param_2)));
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return;
}
