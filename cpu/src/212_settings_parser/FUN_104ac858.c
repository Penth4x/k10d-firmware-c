/* @k10d FUN_104ac858 @ 0x104ac858
 * unit: 212_settings_parser (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint16_t FUN_104ac858(uint16_t param_1)

{
  uint16_t uStack_6;
  
  uStack_6 = (uStack_6 & ~(((uint64_t)0xff) << 0)) | ((((uint64_t)((uint8_t)((ushort)param_1 >> 8))) & ((uint64_t)0xff)) << 0);
  uStack_6 = (uStack_6 & ~(((uint64_t)0xff) << 8)) | ((((uint64_t)((uint8_t)param_1)) & ((uint64_t)0xff)) << 8);
  uStack_6 = CONCAT11((uint8_t)uStack_6,((uint8_t)((uint64_t)(uStack_6) >> 0)));
  return uStack_6;
}
