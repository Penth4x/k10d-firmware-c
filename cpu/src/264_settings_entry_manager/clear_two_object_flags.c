/* @k10d clear_two_object_flags @ 0x1050019c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

uint32_t clear_two_object_flags(cls_105d4c70 *param_1)

{
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(param_1->field_0x14 + 0x10),0);
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(param_1->field_0x14 + 0x11),0);
  return 1;
}
