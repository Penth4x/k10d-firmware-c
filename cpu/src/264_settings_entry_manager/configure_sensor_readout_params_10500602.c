/* @k10d configure_sensor_readout_params_10500602 @ 0x10500602
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void configure_sensor_readout_params_10500602(int param_1,uint32_t *param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar2 = (uint)param_2[6] >> 9 & 0xffff;
  if (0x7fff < uVar2) {
    uVar2 = 0x7fff;
  }
  FUN_10453098((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(uVar2));
  FUN_1045302c((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (uint)(*param_2));
  FUN_10453050((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (uint)(param_2[1]));
  FUN_10453074((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (uint)(param_2[2]));
  FUN_104530cc((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (uint)(param_2[3]));
  FUN_10452f92((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(*(uint16_t *)(param_2 + 4)));
  FUN_10452fb4((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)((int)(uint)*(ushort *)(param_2 + 4) >> 1));
  FUN_10452fd6((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(*(uint16_t *)(param_2 + 4)));
  FUN_10452ff8((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(*(uint16_t *)((int)param_2 + 0x12)));
  FUN_10453156((uint32_t)(*(int *)(param_1 + 0x14) + 0x10), (int)(1));
  FUN_10453156((uint32_t)(*(int *)(param_1 + 0x14) + 0x10), (int)(0));
  iVar1 = FUN_1045318c((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  while (iVar1 != 0) {
    iVar1 = FUN_1045318c((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  }
  set_bit_14_in_ram40030400(*(int *)(param_1 + 0x14) + 0x10,1);
  iVar1 = FUN_1045312e((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  while (iVar1 == 0) {
    iVar1 = FUN_1045312e((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  }
  FUN_104531a2((uint32_t)(*(int *)(param_1 + 0x14) + 0x10), (int)(1));
  set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  FUN_104534a8((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  FUN_10453492((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  FUN_10453384((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  if (param_2[10] == 1) {
    uVar3 = 1;
  }
  else {
    uVar3 = 2;
  }
  FUN_104532f4((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (uint32_t)(uVar3));
  FUN_1045342e((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  initialize_white_balance_tables(param_1,param_2[8]);
  FUN_104535dc((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (uint32_t)(*(uint16_t *)(param_2 + 5)));
  if (*(char *)(param_2 + 9) == '\0') {
    FUN_10453606((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (uint32_t)(*(uint16_t *)((int)param_2 + 0x12)));
    iVar1 = *(int *)(param_1 + 0x14);
    uVar2 = (uint)*(ushort *)(param_2 + 4);
  }
  else {
    iVar1 = FUN_10452d50((uint32_t)(*(uint32_t *)(param_1 + 0x14)));
    if (iVar1 == 1) {
      uVar2 = 2;
    }
    else {
      iVar1 = FUN_10452d50((uint32_t)(*(uint32_t *)(param_1 + 0x14)));
      if (iVar1 == 2) {
        uVar2 = 4;
      }
      else {
        iVar1 = FUN_10452d50((uint32_t)(*(uint32_t *)(param_1 + 0x14)));
        uVar2 = 8;
        if (iVar1 != 3) {
          uVar2 = 1;
        }
      }
    }
    FUN_10453606((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (uint32_t)(*(ushort *)((int)param_2 + 0x12) / uVar2));
    iVar1 = *(int *)(param_1 + 0x14);
    uVar2 = *(ushort *)(param_2 + 4) / uVar2;
  }
  FUN_10453630((uint32_t)(iVar1 + 0x11), (uint32_t)(uVar2));
  FUN_104533f4((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(*(char *)(param_2 + 0xb) != '\0'));
  set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0x2000);
  set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0xff);
  FUN_10452b14((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
  set_ram_flag_40030001(*(int *)(param_1 + 0x14) + 0x11,1);
  return;
}
