/* @k10d update_object_state_and_call_vtable @ 0x104b1e76
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"

void update_object_state_and_call_vtable(int param_1,uint32_t param_2)

{
  usb_msc_data_pipe_set_cb((UsbMscDataPipe *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x40))), (void *)(uintptr_t)(param_2));
  usb_ptp_data_pipe_set_cb((UsbPtpDataPipe *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x44))), (void *)(uintptr_t)(param_2));
  *(uint32_t *)(*(int *)(param_1 + 0x30) + 4) = param_2;
  return;
}
