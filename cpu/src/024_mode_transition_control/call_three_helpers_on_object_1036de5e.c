/* @k10d call_three_helpers_on_object_1036de5e @ 0x1036de5e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on the given object pointer, passing a derived offset
 *   and a zero constant.
 * summary:
 *   The function takes a single object pointer and calls reset_object_fields_and_call_base
 *   on the field at offset 0x9c, then calls dispatch_object_state_update_1036e02a with the
 *   object and 0, and finally calls empty_stub_1036e028 with the object. No return value is
 *   produced. The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a sequence of three calls on the input object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"

void call_three_helpers_on_object_1036de5e(cls_10557ecc *mode_ctrl)

{
  /* pass byte-address of field_0x9c as a cls_105b9458* (asm: r4 = param_1 + 0x9c) */
  reset_object_fields_and_call_base((cls_105b9458 *)&mode_ctrl->field_0x9c);
  dispatch_object_state_update_1036e02a(mode_ctrl, 0);
  /* callee takes uint32_t; asm passes the raw pointer value in r4 */
  empty_stub_1036e028((void *)mode_ctrl);
  return;
}
