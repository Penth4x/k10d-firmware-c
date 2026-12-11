/* @k10d init_object_with_mode_and_flags @ 0x104410a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_object_with_mode_and_flags(int param_1,uint param_2,byte param_3,byte param_4,byte param_5)

{
  uint uVar1;
  
  **(uint8_t **)(param_1 + 0x24) = 0;
  **(uint8_t **)(param_1 + 0x2c) = 0;
  *(uint8_t *)(param_1 + 0x3e) = **(uint8_t **)(param_1 + 0x28);
  **(uint8_t **)(param_1 + 0x30) = 0;
  FUN_1044175a((int)(*(uint32_t *)(param_1 + 0x1c)));
  *(short *)(param_1 + 0x3c) = (short)param_2;
  if (param_2 < 2) {
    uVar1 = 0;
  }
  else {
    uVar1 = param_2 - 2 & 0xffff;
  }
  if ((uVar1 & 1) == 0) {
    FUN_10441824((int)(__frv_reg_unset(4)));
  }
  else {
    FUN_10441836((int)(*(uint32_t *)(param_1 + 0x1c)));
  }
  FUN_104417d4((int)(*(uint32_t *)(param_1 + 0x1c)), (uint16_t)(uVar1 >> 1));
  FUN_10441774((int)(*(uint32_t *)(param_1 + 0x1c)));
  **(uint8_t **)(param_1 + 0x20) = 0x30;
  **(byte **)(param_1 + 0x24) = param_5 & 0xc0 | param_4 & 0x20 | param_3 & 0x10;
  return;
}
