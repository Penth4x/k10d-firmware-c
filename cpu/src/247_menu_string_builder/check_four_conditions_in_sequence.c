/* @k10d check_four_conditions_in_sequence @ 0x104dcbea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_four_conditions_in_sequence(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = compute_struct_offset_104d6852(param_2,1);
  return_r4_passthrough_104d7940(uVar1);
  iVar2 = ((uint8_t (*)())FUN_104d7118)();
  if (iVar2 != 0) {
    FUN_104d794a((int)(uVar1));
    iVar2 = ((uint8_t (*)())FUN_104d733e)();
    if (iVar2 != 0) {
      FUN_104d7952((int)(uVar1));
      iVar2 = ((uint8_t (*)())FUN_104d7534)();
      if (iVar2 != 0) {
        FUN_104d796a((int)(uVar1));
        iVar2 = ((uint8_t (*)())FUN_104d7830)();
        if (iVar2 != 0) {
          return 1;
        }
        return 0;
      }
    }
  }
  return 0;
}
