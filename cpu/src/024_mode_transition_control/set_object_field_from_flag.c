/* @k10d set_object_field_from_flag @ 0x1036dfb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_object_field_from_flag(cls_10557ecc *obj)

{
  if (*(uint8_t *)&obj->field_0x2b4 == 0) {
    obj->field_0x14 = (uint32_t)&obj->field_0x18;
  }
  else {
    obj->field_0x14 = 0x80018060;
  }
  return;
}
