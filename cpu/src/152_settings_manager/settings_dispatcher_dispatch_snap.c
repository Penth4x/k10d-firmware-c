/* @k10d settings_dispatcher_dispatch_snap @ 0x1046c414
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts the byte at offset 0x858 from param_3 and forwards it to
 *   settings_dispatcher_invoke_slot with param_1, param_2, and param_3.
 * summary:
 *   This function acts as a thin wrapper around settings_dispatcher_invoke_slot. It reads a
 *   single byte from the memory location param_3 + 0x858 and passes it as the second
 *   argument to the callee. The return value of settings_dispatcher_invoke_slot is returned
 *   directly. The specific role of the byte at offset 0x858 and the behavior of
 *   settings_dispatcher_invoke_slot are not known from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t settings_dispatcher_dispatch_snap(int param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  
  uVar1 = settings_dispatcher_invoke_slot(param_1,(uint)*(byte *)(param_3 + 0x858),param_2,(void *)param_3);
  return uVar1;
}
