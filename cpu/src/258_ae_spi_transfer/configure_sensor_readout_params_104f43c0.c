/* @k10d configure_sensor_readout_params_104f43c0 @ 0x104f43c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"
#include "async_listener_slot.h"

void configure_sensor_readout_params_104f43c0(int param_1,void *param_2,uint32_t *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;
  uint uVar6;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x18),param_2);
  prime_sensor_fe_set_reg_8202(*(uint32_t *)(param_1 + 0xc),1);
  prime_sensor_fe_set_reg_8302(*(uint32_t *)(param_1 + 0xc),0);
  uVar1 = (uint)*(ushort *)((int)param_3 + 0x1e);
  uVar4 = 0x400;
  uVar3 = (int)uVar1 >> 10;
  uVar6 = uVar1 + uVar3 * -0x400 & 0xffff;
  while (0x400 < uVar6) {
    uVar4 = uVar4 - 0x80 & 0xffff;
    uVar3 = uVar1 / uVar4;
    uVar6 = uVar1 % uVar4;
  }
  if (uVar6 == 0) {
    if (uVar3 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = uVar3 - 1;
    }
    uVar3 = uVar3 & 0xffff;
    uVar6 = uVar4;
  }
  prime_sensor_fe_set_reg_8212((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(uVar4), (short)(uVar3), (ushort)(uVar6));
  prime_sensor_fe_set_reg_8102((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(*param_3));
  switch(param_3[1]) {
  case 0:
    uVar5 = 0x300;
    break;
  case 1:
  case 2:
    uVar5 = 0x200;
    break;
  case 3:
  case 4:
    uVar5 = 0;
    break;
  case 5:
    uVar5 = 0x10;
    break;
  default:
    goto LAB_104f4532;
  case 7:
    uVar5 = 0x10;
  }
  prime_b2y_lut_set_reg_0002_2(*(uint32_t *)(param_1 + 0x10),uVar5);
LAB_104f4532:
  prime_sensor_fe_set_reg_8204(*(uint32_t *)(param_1 + 0xc),param_3[4]);
  prime_sensor_fe_set_reg_8208(*(uint32_t *)(param_1 + 0xc),param_3[5]);
  prime_sensor_fe_set_reg_820c(*(uint32_t *)(param_1 + 0xc),param_3[6]);
  prime_sensor_fe_set_reg_8210(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)(param_3 + 7));
  if (*(char *)(param_3 + 3) == '\0') {
    prime_b2y_lut_set_chroma_enable(*(uint32_t *)(param_1 + 0x10), 0);
    prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),0);
    uVar5 = 0;
    goto LAB_104f45c2;
  }
  prime_b2y_lut_set_chroma_enable(*(uint32_t *)(param_1 + 0x10), *(uint8_t *)(param_3 + 3));
  prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),param_3[2]);
  iVar2 = param_3[2];
  if (iVar2 == 2) {
    prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),1);
    uVar5 = 0x101;
LAB_104f45f6:
    prime_b2y_lut_set_reg_0e00_2(*(uint32_t *)(param_1 + 0x10),uVar5);
  }
  else {
    if (iVar2 == 1) {
      uVar5 = 1;
LAB_104f45c2:
      prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),uVar5);
      uVar5 = 0x122;
      goto LAB_104f45f6;
    }
    if (iVar2 == 0) {
      uVar5 = 0;
      goto LAB_104f45c2;
    }
  }
  prime_sensor_fe_set_reg_8120(*(int *)(param_1 + 0xc) + 0x11,*(uint8_t *)(param_3 + 8));
  prime_sensor_fe_set_reg_8120_2(*(int *)(param_1 + 0xc) + 0x11,*(uint8_t *)((int)param_3 + 0x21));
  prime_sensor_fe_set_reg_8120_3(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x22));
  iVar2 = param_3[9];
  if (iVar2 == 0) {
    uVar5 = 0;
  }
  else if (iVar2 == 1) {
    uVar5 = 1;
  }
  else if (iVar2 == 2) {
    uVar5 = 2;
  }
  else {
    if (iVar2 != 3) goto LAB_104f466e;
    uVar5 = 3;
  }
  prime_sensor_fe_set_reg_8120_4(*(int *)(param_1 + 0xc) + 0x11,uVar5);
LAB_104f466e:
  prime_sensor_fe_set_reg_8124(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)(param_3 + 10));
  prime_sensor_fe_set_reg_8126(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x2a));
  prime_sensor_fe_set_reg_8128(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)(param_3 + 0xb));
  prime_sensor_fe_set_reg_812a(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x2e));
  prime_sensor_fe_set_reg_8280(*(int *)(param_1 + 0xc) + 0x11,*(uint8_t *)(param_3 + 0xc));
  prime_sensor_fe_set_reg_8282(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x32),
               *(uint16_t *)(param_3 + 0xd));
  set_irq_enable_bit(*(int *)(param_1 + 0x14),-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(*(uint32_t *)(param_1 + 0xc),1);
  prime_b2y_lut_set_reg_0000(*(uint32_t *)(param_1 + 0x10),1);
  prime_sensor_fe_set_reg_8100(*(uint32_t *)(param_1 + 0xc),1);
  return;
}
