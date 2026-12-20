/* @k10d check_object_flag_at_offset_0x14 @ 0x104f274c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns true if a helper reports value 1 for the field at offset 0x10 of the given
 *   object.
 * summary:
 *   Reads the 32-bit field at param_1 + 0x10 and passes it to cpucom_status_ctx_get_field
 *   with a second argument of 0x14. The result is compared to 1 and returned as a boolean.
 *   The role of cpucom_status_ctx_get_field and the meaning of the 0x14 argument are
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_ctx.h"

bool check_object_flag_at_offset_0x14(int param_1)

{
  int iVar1;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), 0x14);
  return iVar1 == 1;
}
