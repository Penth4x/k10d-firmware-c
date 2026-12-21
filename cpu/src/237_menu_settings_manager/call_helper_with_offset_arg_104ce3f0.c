/* @k10d call_helper_with_offset_arg_104ce3f0 @ 0x104ce3f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 4 of the object and calls a helper with that pointer plus
 *   4.
 * summary:
 *   This is virtual slot 5 of cls_105b9634. It dereferences the field at param_1+4, adds 4
 *   to the resulting value, and passes it as the sole argument to rtos_task_start. No
 *   other side effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_task.h"

void call_helper_with_offset_arg_104ce3f0(cls_105b9634 *param_1)

{
  rtos_task_start((cls_105a2c1c *)((param_1->field_0x4 + 4)));
  return;
}
