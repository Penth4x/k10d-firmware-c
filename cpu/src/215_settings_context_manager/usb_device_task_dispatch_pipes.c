/* @k10d dispatch_subsystem_init_flags @ 0x104b39d6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally invokes six subsystem initialization routines based on bits in a flag
 *   word.
 * summary:
 *   The function takes a base pointer and a 32-bit flag parameter. It checks specific bits
 *   (0x400 through 0x10000) and calls corresponding helper functions, passing either the
 *   value at offset 0x2c or 0x30 of the base pointer as an argument. The callees are
 *   unnamed, so the specific subsystems being initialized are not identifiable from the
 *   provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"

void usb_device_task_dispatch_pipes(int param_1,uint param_2)

{
  if ((param_2 & 0x400) != 0) {
    usb_msc_data_pipe_start_rx((UsbMscDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)));
  }
  if ((param_2 & 0x800) != 0) {
    usb_msc_data_pipe_start_tx((UsbMscDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)));
  }
  if ((param_2 & 0x1000) != 0) {
    usb_msc_data_pipe_stall_rx((UsbMscDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)));
  }
  if ((param_2 & 0x2000) != 0) {
    usb_msc_data_pipe_stall_tx((UsbMscDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)));
  }
  if ((param_2 & 0x8000) != 0) {
    usb_ptp_data_pipe_start_rx((UsbPtpDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0x30)));
  }
  if ((param_2 & 0x10000) != 0) {
    usb_ptp_data_pipe_start_tx((UsbPtpDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0x30)));
  }
  return;
}
