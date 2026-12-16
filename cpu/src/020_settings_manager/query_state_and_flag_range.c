/* @k10d query_state_and_flag_range @ 0x1036c53e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 020_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a state value via a helper, optionally stores it, and returns 1 if the value is
 *   in the range 2-6.
 * summary:
 *   Calls read_field_from_param_offset with param_1 to obtain a state value. If param_2 is
 *   non-null, the value is written to *param_2. The function returns 1 if the value is
 *   between 2 and 6 inclusive, otherwise 0. The specific meaning of the state value and the
 *   helper's role are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t query_state_and_flag_range(cls_10557c88_hdr *obj, uint32_t *state_out)

{
  uint32_t state_value;
  uint32_t result;

  result = 0;
  state_value = read_field_from_param_offset(obj);
  if (state_out != (uint32_t *)0x0) {
    *state_out = state_value;
  }
  switch (state_value) {
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
    result = 1;
  default:
    break;
  }
  return result;
}
