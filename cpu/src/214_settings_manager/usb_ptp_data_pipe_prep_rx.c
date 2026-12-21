/* @k10d call_once_if_flag_zero @ 0x104b3080
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

bool usb_ptp_data_pipe_prep_rx(int param_1,uint32_t param_2,uint32_t param_3)

{
  bool bVar1;
  
  bVar1 = *(int *)(param_1 + 0x18) == 0;
  if (bVar1) {
    usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 0xc))),param_2,param_3,0);
    *(uint32_t *)(param_1 + 0x18) = 1;
  }
  return bVar1;
}
