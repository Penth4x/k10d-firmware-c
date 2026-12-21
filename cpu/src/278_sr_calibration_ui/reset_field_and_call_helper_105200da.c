/* @k10d reset_field_and_call_helper_105200da @ 0x105200da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

void reset_field_and_call_helper_105200da(cls_105d7078 *param_1)

{
  param_1->field_0xc = 0;
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x4)), (uint32_t)(0), (uint32_t)(0), (uint8_t)(0));
  return;
}
