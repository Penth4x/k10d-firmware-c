/* @k10d FUN_104e4422 @ 0x104e4422
 * unit: 252_factory_diagnostic_screen (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void FUN_104e4422(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x40) = param_2;
  *(uint32_t *)(param_1 + 0x44) = param_3;
  return;
}
