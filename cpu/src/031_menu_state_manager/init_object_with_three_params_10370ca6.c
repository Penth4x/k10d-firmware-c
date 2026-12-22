/* @k10d init_object_with_three_params_10370ca6 @ 0x10370ca6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a virtual method and a helper with a fixed constant.
 * summary:
 *   The function calls a virtual method (slot 2) on an object at 0x80015d04. It then calls
 *   retry_virtual_call_five_times_10370d7a with the input parameter, an offset pointer
 *   (param_1 + 0x78), a fixed address, a negative constant, and the value 3. It returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"

uint32_t init_object_with_three_params_10370ca6(cls_10557fec *obj)

{
  reset_object_fields_and_call_base((cls_105b9458 *)0x80015d04/*SDRAM*/);
  retry_virtual_call_five_times_10370d7a((void *)obj, (int)&obj->field_0x78, 0x80015af0/*SDRAM*/, -0x7ffea2fc, 3);
  return 1;
}
