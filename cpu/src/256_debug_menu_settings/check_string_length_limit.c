/* @k10d check_string_length_limit @ 0x104f27f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary string object from a field in param_1 and checks if its length
 *   equals 0x22.
 * summary:
 *   Allocates a temporary object via cpucom_button_status_new, initializes it using
 *   cpucom_status_get_pkt_a with a pointer from param_1+8, and calls a virtual method at
 *   0x10460cd4 with argument 0x22. Returns true if the method returns 0. The specific role
 *   of the string or the 0x22 limit is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_button_status.h"
#include "cpucom_status_channel.h"

bool check_string_length_limit(int param_1)

{
  int iVar1;
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_button_status_has_field((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (int)(0x22));
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return iVar1 == 0;
}
