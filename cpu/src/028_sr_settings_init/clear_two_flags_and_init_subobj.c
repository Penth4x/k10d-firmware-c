/* @k10d clear_two_flags_and_init_subobj @ 0x103702b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 028_sr_settings_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void clear_two_flags_and_init_subobj(cls_10557f3c *obj)

{
  obj->_pad_0xc0[4] = 0;
  obj->field_0xc7 = 0;
  eventflag_clr_flg(&obj->field_0xbc, 2);
  set_flg_obj(&obj->field_0xbc, 0x1);
  return;
}
