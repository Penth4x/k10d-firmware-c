/* @k10d forward_param_to_global_offset @ 0x1036c4e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 020_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t forward_param_to_global_offset(void *obj, uint32_t value)
{
  uint32_t singleton;
  uint32_t target_field;

  singleton = get_or_create_singleton_object_10390eea();
  target_field = *(uint32_t *)(singleton + 4); /* singleton member at offset 0x4 */
  return forward_two_params_to_helper_10390990(target_field, value);
}
