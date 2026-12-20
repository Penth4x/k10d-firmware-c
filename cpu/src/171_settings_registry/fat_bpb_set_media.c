/* @k10d fat_bpb_set_media @ 0x1047f688
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_bpb_set_media(int *param_1,uint8_t param_2)

{
  *(uint8_t *)(*param_1 + 0x15) = param_2;
  return;
}
