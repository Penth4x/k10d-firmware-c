/* @k10d check_string_length_equals_30 @ 0x104f23e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs a string object from a pointer, checks if its length is 30, and returns true
 *   if it is.
 * summary:
 *   The function allocates a temporary object on the stack using cpucom_button_status_new. It
 *   initializes this object with a value from param_1+8 via cpucom_status_get_pkt_a. It
 *   then calls an unknown function at 0x10460cd4 with the object and the constant 0x1e (30)
 *   to retrieve a value, likely a length or comparison result. Finally, it cleans up the
 *   temporary object and returns true if the retrieved value is 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_button_status.h"
#include "cpucom_status_channel.h"
#include "console_uart.h"

bool check_string_length_equals_30(int param_1)

{
  int iVar1;
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_button_status_has_field((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (int)(0x1e));
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return iVar1 == 0;
}
