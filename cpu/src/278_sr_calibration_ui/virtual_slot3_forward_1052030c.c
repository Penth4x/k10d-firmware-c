/* @k10d virtual_slot3_forward_1052030c @ 0x1052030c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to invoke_virtual_slot_6_and_store_ref and returns.
 * summary:
 *   This is virtual method slot 3 of class cls_105d70c8. It takes param_1 and an implicit
 *   stack value (param_5) and passes both to the single callee
 *   invoke_virtual_slot_6_and_store_ref. No other logic, state mutation, or camera-specific
 *   behavior is visible in this function itself.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void virtual_slot3_forward_1052030c(cls_105d70c8 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  
  invoke_virtual_slot_6_and_store_ref((int)(param_1),(int *)(param_5));
  return;
}
