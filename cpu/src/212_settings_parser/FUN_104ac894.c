/* @k10d FUN_104ac894 @ 0x104ac894
 * unit: 212_settings_parser (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

char FUN_104ac894(char *param_1)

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
