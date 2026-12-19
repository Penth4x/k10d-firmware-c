/* @k10d query_object_via_temp_buffer_104f2788 @ 0x104f2788
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, calls virtual
 *   slot 2 with arg 1, and returns the low byte of the result.
 * summary:
 *   Allocates a stack object via cpucom_lens_info_new, calls cpucom_status_get_pkt_fh with
 *   *(param_1+8) and the new object, then invokes virtual method slot 2
 *   (cpucom_lens_info_get_field) on that object with argument 1. The object is
 *   destroyed via cpucom_lens_info_delete, and the low 8 bits of the virtual call's return
 *   value are returned to the caller. The role of the underlying data or subsystem is not
 *   determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"

uint query_object_via_temp_buffer_104f2788(int param_1)

{
  uint uVar1;
  cls_105a6cfc acStack_54 [19];
  
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_54);
  uVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  return uVar1 & 0xff;
}
