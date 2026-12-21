/* @k10d invoke_virtual_method_on_object_10520240 @ 0x10520240
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

void invoke_virtual_method_on_object_10520240(cls_105d70a0 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  int iVar1;
  
  param_1->field_0x4 = param_5;
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x10)), (uint32_t)(&param_1->field_0x8), (uint32_t)(1), (uint8_t)(0));
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[8].fn)
            ((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[8].adj,1,param_1->field_0x10);
  return;
}
