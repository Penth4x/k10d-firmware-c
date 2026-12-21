/* @k10d reset_field_and_call_helper_10520170 @ 0x10520170
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

uint32_t reset_field_and_call_helper_10520170(cls_105d7078 *param_1,uint32_t param_2)

{
  param_1->field_0xc = 0;
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x4)), (uint32_t)(0), (uint32_t)(0), (uint8_t)(0));
  return param_2;
}
