/* @k10d FUN_105361fc @ 0x105361fc
 * unit: 293_system_parameter_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void FUN_105361fc(int param_1,uint8_t param_2,uint32_t param_3,uint32_t param_4)

{
  *(uint8_t *)(param_1 + 0x14) = param_2;
  *(uint32_t *)(param_1 + 0x18) = param_3;
  *(uint32_t *)(param_1 + 0x1c) = param_4;
  return;
}
