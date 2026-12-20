/* @k10d store_second_field_result @ 0x1051ce6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 276_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_image_slot_table.h"

uint32_t store_second_field_result(cls_105d6c88 *param_1)

{
  uint32_t uVar1;
  
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)param_1),2);
  param_1->field_0x30 = uVar1;
  return 1;
}
