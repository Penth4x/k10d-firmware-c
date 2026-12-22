/* @k10d init_object_with_three_params_1036aec2 @ 0x1036aec2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a virtual method and a helper with a fixed SDRAM
 *   address.
 * summary:
 *   The function calls a virtual method (slot 2) on an object at 0x80015d04. It then calls
 *   retry_virtual_call_until_success_1036ad06 with the input parameter, an offset pointer
 *   (param_1 + 0x3c), a fixed SDRAM address (0x80015af0), a constant, and the value 3. It
 *   returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"

uint32_t init_object_with_three_params_1036aec2(cls_10557ba8 *obj)

{
  reset_object_fields_and_call_base((cls_105b9458 *)0x80015d04/*SDRAM*/);
  retry_virtual_call_until_success_1036ad06((void *)obj, (int)&obj->field_0x3c,
                                            0x80015af0/*SDRAM*/, -0x7ffea2fc, 3);
  return 1;
}
