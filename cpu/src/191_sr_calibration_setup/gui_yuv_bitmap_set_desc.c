/* @k10d gui_yuv_bitmap_set_desc @ 0x1048d938
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_yuv_bitmap_set_desc(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  return;
}
