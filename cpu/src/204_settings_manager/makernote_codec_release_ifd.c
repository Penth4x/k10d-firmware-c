/* @k10d makernote_codec_release_ifd @ 0x1049b48a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void makernote_codec_release_ifd(cls_105b5814 *param_1,int *param_2)

{
  if (param_2 != (int *)0x0) {
    forward_two_args_to_helper_1049a1c4(&param_1->field_0x4,param_2[1]);
    (((vtbl_entry*)(*param_2))[1].fn)((int)*(short *)(*param_2 + 8) + (int)param_2,3);
  }
  return;
}
