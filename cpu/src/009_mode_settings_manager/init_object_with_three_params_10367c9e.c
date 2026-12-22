/* @k10d init_object_with_three_params_10367c9e @ 0x10367c9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a virtual method and a helper with a fixed SDRAM
 *   address and value 3.
 * summary:
 *   The function calls reset_object_fields_and_call_base with a fixed SDRAM address
 *   (0x80015d04). It then calls retry_virtual_call_five_times_103682ac with param_1,
 *   param_1+0x40, another SDRAM address (0x80015af0), a large negative constant, and the
 *   value 3. It returns 1. The specific subsystem is not identifiable from the provided
 *   pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"

uint32_t init_object_with_three_params_10367c9e(cls_105579a8 *obj)

{
  reset_object_fields_and_call_base((cls_105b9458 *)0x80015d04/*SDRAM*/);
  retry_virtual_call_five_times_103682ac((void *)obj, (int)&obj->field_0x40, 0x80015af0/*SDRAM*/, (int)0x80015d04, 3);
  return 1;
}
