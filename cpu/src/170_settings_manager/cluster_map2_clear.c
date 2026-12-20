/* @k10d cluster_map2_clear @ 0x1047e22a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool cluster_map2_clear(cls_105aae94 *param_1)

{
  bool bVar1;
  
  bVar1 = cluster_map_clear((cls_105aaebc *)param_1);
  if (bVar1) {
    fill_byte_array((char*)(param_1) ->field_0x10,0,param_1->field_0x4 << 2);
    fill_byte_array((char*)(param_1) ->field_0x14,0,param_1->field_0x4 << 2);
  }
  return bVar1;
}
