/* @k10d construct_and_call_with_param_104f3368 @ 0x104f3368
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, initializes it from param_1, calls a function with it
 *   and param_2, then destroys it.
 * summary:
 *   The function allocates a stack-based object using cls_105a6abc_new. It passes the
 *   object and a value from param_1+8 to cpucom_status_get_pkt_c, likely for
 *   initialization. It then calls an unknown function at 0x1045f2da with the object and
 *   param_2. Finally, it cleans up the object with cls_105a6abc_delete. The specific camera
 *   subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_channel.h"

void construct_and_call_with_param_104f3368(int param_1,void *param_2)

{
  cls_105a6abc acStack_1c [5];
  
  cls_105a6abc_new(acStack_1c);
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  FUN_1045f2da((int)(acStack_1c), (int)(param_2));
  cls_105a6abc_delete(acStack_1c,2);
  return;
}
