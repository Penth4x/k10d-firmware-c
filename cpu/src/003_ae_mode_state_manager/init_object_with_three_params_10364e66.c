/* @k10d init_object_with_three_params_10364e66 @ 0x10364e66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a virtual method and a helper with derived offsets.
 * summary:
 *   The function calls a virtual method (slot 2) on an object at 0x80015d04. It then calls
 *   retry_virtual_call_until_not_three_10364f3c with the input parameter, an offset of
 *   0x23c, two negative constants, and the value 3. It returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"

uint32_t init_object_with_three_params_10364e66(cls_10559218 *obj)

{
  uint32_t mode_id;

  reset_object_fields_and_call_base((cls_105b9458 *)0x80015d04/*SDRAM*/);
  mode_id = 3;
  retry_virtual_call_until_not_three_10364f3c(obj,(int)obj + 0x23c,-0x7ffea510,-0x7ffea2fc,mode_id);
  return 1;
}
