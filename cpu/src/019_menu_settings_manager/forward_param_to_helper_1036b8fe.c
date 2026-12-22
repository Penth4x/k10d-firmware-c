/* @k10d forward_param_to_helper_1036b8fe @ 0x1036b8fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_buf_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void forward_param_to_helper_1036b8fe(uint32_t param)

{
  uint32_t obj_ptr = _DAT_8000439c; /* SDRAM: global object pointer */
  call_subroutine_on_field_0x48(obj_ptr, param);
  return;
}
