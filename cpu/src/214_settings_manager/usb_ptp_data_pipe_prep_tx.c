/* @k10d init_object_if_flag_zero @ 0x104b30ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

bool usb_ptp_data_pipe_prep_tx(int param_1,uint32_t param_2,uint32_t param_3)

{
  bool bVar1;
  
  bVar1 = *(int *)(param_1 + 0x18) == 0;
  if (bVar1) {
    usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 0xc))), (uint32_t)(param_2), (uint32_t)(param_3), (uint8_t)(0));
    *(uint32_t *)(param_1 + 0x18) = 2;
  }
  return bVar1;
}
