/* @k10d dispatch_on_first_char @ 0x104759d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_on_first_char(uint32_t param_x0,uint32_t param_x1,uint32_t param_x2,uint32_t param_x3)

{
  char *param_x3;
  
  if (*param_x3 == '\0') {
    call_init_then_dispatch_two_params((uint32_t)param_x0, (uint32_t)param_x1);
  }
  else {
    format_two_byte_pair_as_ascii((uint32_t)param_x0, (uint32_t)param_x1, (uint32_t)param_x2, (uint32_t)param_x3);
  }
  return;
}
