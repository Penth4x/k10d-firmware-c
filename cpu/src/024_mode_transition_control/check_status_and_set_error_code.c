/* @k10d check_status_and_set_error_code @ 0x1036e444
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"

uint32_t check_status_and_set_error_code(cls_10557ecc *obj, uint32_t *p_error_code)

{
  uint32_t result;
  int status;

  result = 1;
  status = read_field_from_param_offset(&obj->base_10557c88);
  if (status == 1) {
    *p_error_code = 0xe;
    result = 0;
  }
  else if (((char *)obj)[0xf8] == '\0') {
    status = read_struct_field_at_index_104c2890((void *)0x80015b24, 0);
    if (status == 0) {
      *p_error_code = 0xd;
      result = 0;
    }
  }
  else {
    *p_error_code = 0xf;
    result = 0;
  }
  return result;
}
