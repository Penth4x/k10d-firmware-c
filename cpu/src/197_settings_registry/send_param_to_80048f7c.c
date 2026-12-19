/* @k10d send_param_to_80048f7c @ 0x10493142
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 197_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"

uint32_t send_param_to_80048f7c(uint32_t value)

{
  uint32_t stored_value;

  stored_value = value;
  ptr_vec_push_back((PtrVec *)&DAT_80048f7c/*SDRAM*/, &stored_value);
  return 1;
}
