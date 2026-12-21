#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_desc_util.h"

/* @k10d FUN_104ac858 @ 0x104ac858
 * unit: 212_settings_parser (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint16_t usb_bswap16(uint16_t param_1)

{
  uint16_t uStack_6;
  
  uStack_6 = (uint16_t)((((uint16_t)param_1 & 0xff) << 8) | (((uint16_t)param_1 >> 8) & 0xff));
  return uStack_6;
}

/* @k10d FUN_104ac894 @ 0x104ac894
 * unit: 212_settings_parser (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
char usb_strlen8(char *param_1)

{
  char cVar1;
  char cVar2;
  
  cVar2 = '\0';
  cVar1 = *param_1;
  while (cVar1 != '\0') {
    cVar2 = cVar2 + '\x01';
    param_1 = param_1 + 1;
    cVar1 = *param_1;
  }
  return cVar2;
}
