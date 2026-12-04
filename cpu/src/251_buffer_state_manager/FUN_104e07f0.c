/* @k10d FUN_104e07f0 @ 0x104e07f0
 * unit: 251_buffer_state_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t FUN_104e07f0(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0xc) = param_2;
  return 1;
}
