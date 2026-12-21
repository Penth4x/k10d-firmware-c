/* @k10d clamp_and_call_helper @ 0x104ad89e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"

void scsi_inquiry_cmd_set_vendor(int param_1,uint32_t param_2,int param_3)

{
  if (8 < param_3) {
    param_3 = 8;
  }
  usb_buf_copy_bytes_raw((uint8_t *)(*(int *)(param_1 + 0x20) + 8),(uint8_t *)param_2,param_3,0);
  return;
}
