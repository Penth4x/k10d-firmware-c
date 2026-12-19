/* @k10d exif_file_task_on_progress_event @ 0x1049a9d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_file_task_on_progress_event(cls_105b573c *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0x41100) {
    uVar1 = exif_file_task_report_progress((int)param_1,param_3);
  }
  return uVar1;
}
