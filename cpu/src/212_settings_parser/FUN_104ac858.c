/* @k10d FUN_104ac858 @ 0x104ac858
 * unit: 212_settings_parser (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint16_t FUN_104ac858(uint16_t param_1)

{
  uint16_t uStack_6;
  
  uStack_6 = (uint16_t)((((uint16_t)param_1 & 0xff) << 8) | (((uint16_t)param_1 >> 8) & 0xff));
  return uStack_6;
}
