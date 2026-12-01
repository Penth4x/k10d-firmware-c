/* @k10d read_field_at_offset_100 @ 0x1036c528
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 020_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t read_field_at_offset_100(cls_10599c24 *mode_obj)
{
  uint32_t singleton_ptr;
  uint32_t sub_obj_ptr;

  singleton_ptr = get_or_create_singleton_object_10390eea();
  sub_obj_ptr = *(uint32_t *)(singleton_ptr + 4);
  return *(uint32_t *)(sub_obj_ptr + 0x64);
}
