/* @k10d configure_sensor_readout_params_104f3de0 @ 0x104f3de0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Configures sensor readout geometry and timing parameters from a settings struct.
 * summary:
 *   The function takes a settings struct (param_3) and writes numerous fields to two object
 *   pointers stored in param_1 (at offsets 0xc and 0x10). It calculates readout dimensions
 *   (width/height) from fields in param_3, handling alignment and offset calculations. It
 *   then calls a series of setter functions (FUN_1044dxxx, FUN_1044exxx) to apply these
 *   values, likely configuring the image sensor's readout window, binning, and timing. The
 *   final calls enable the configuration.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"
#include "async_listener_slot.h"

void configure_sensor_readout_params_104f3de0(int param_1,void *param_2,uint32_t *param_3)

{
  uint blocks_;
  struct {
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_18;
  short sVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  uint uVar5;
  uint uVar6;
  uint32_t uVar7;
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x18),param_2);
  pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar4,3,1);
  prime_sensor_fe_set_reg_8202(*(uint32_t *)(param_1 + 0xc),0);
  sVar1 = *(short *)(param_3 + 10);
  uVar5 = (uint)*(ushort *)((int)param_3 + 0x26);
  uVar3 = (int)uVar5 >> 10;
  iVar2 = uVar5 + uVar3 * -0x400 + 0x3f;
  if (*(char *)(param_3 + 0xe) != '\0') {
    uVar5 = (uint)*(ushort *)(param_3 + 0x12);
  }
  blocks_ = (int)(((uint)(iVar2 >> 5) >> 0x1a) + iVar2) >> 6 & 0xffffU;
  if (blocks_ == 0) {
    if ((int)uVar3 <= 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = uVar3 - 1;
    }
    uVar3 = uVar3 & 0xffff;
  }
  prime_sensor_fe_set_reg_810c((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (short)(uVar3), (short)(blocks_));
  prime_sensor_fe_set_reg_810e((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(0x10));
  prime_sensor_fe_set_reg_8110((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(sVar1 + 0x10));
  uVar6 = 0x400;
  if (uVar5 <= uVar3 * 0x400 && uVar3 * 0x400 - uVar5 != 0) {
    do {
      uVar6 = uVar6 - 0x80 & 0xffff;
    } while ((int)uVar5 <= (int)(uVar6 * uVar3) && uVar6 * uVar3 - uVar5 != 0);
  }
  uVar5 = uVar5 - uVar6 * uVar3 & 0xffff;
  if (uVar5 == 0) {
    if (uVar3 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = uVar3 - 1;
    }
    uVar3 = uVar3 & 0xffff;
    uVar5 = uVar6;
  }
  prime_sensor_fe_set_reg_8212((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(uVar6), (short)(uVar3), (ushort)(uVar5));
  prime_sensor_fe_set_reg_8102((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(*param_3));
  prime_sensor_fe_set_reg_8100_2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(param_3[1]));
  prime_sensor_fe_set_reg_8108_2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (short)(0));
  switch(param_3[1]) {
  case 0:
    uVar7 = 0x300;
    break;
  case 1:
  case 2:
    uVar7 = 0x200;
    break;
  case 3:
  case 4:
    uVar7 = 0;
    break;
  case 5:
    uVar7 = 0x10;
    break;
  default:
    goto LAB_104f3f5e;
  case 7:
    uVar7 = 0x10;
  }
  prime_b2y_lut_set_reg_0002_2(*(uint32_t *)(param_1 + 0x10),uVar7);
LAB_104f3f5e:
  prime_sensor_fe_set_reg_8302(*(uint32_t *)(param_1 + 0xc),*(uint8_t *)((int)param_3 + 0xd));
  if (*(char *)((int)param_3 + 0xd) == '\0') {
    prime_sensor_fe_set_reg_8104(*(int *)(param_1 + 0xc),param_3[4]);
  }
  else {
    prime_sensor_fe_set_reg_8304(*(int *)(param_1 + 0xc) + 0x10,param_3[0xb]);
    prime_sensor_fe_set_reg_8308(*(int *)(param_1 + 0xc) + 0x10,param_3[0xc]);
    prime_sensor_fe_set_reg_830c(*(int *)(param_1 + 0xc) + 0x10,param_3[0xd]);
  }
  prime_sensor_fe_set_reg_8108(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)(param_3 + 5));
  prime_sensor_fe_set_reg_810a(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)((int)param_3 + 0x16));
  prime_sensor_fe_set_reg_8204(*(uint32_t *)(param_1 + 0xc),param_3[6]);
  prime_sensor_fe_set_reg_8208(*(uint32_t *)(param_1 + 0xc),param_3[7]);
  prime_sensor_fe_set_reg_820c(*(uint32_t *)(param_1 + 0xc),param_3[8]);
  prime_sensor_fe_set_reg_8210(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)(param_3 + 9));
  if (*(char *)(param_3 + 3) == '\0') {
    prime_b2y_lut_set_chroma_enable(*(uint32_t *)(param_1 + 0x10),0);
    prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),0);
    uVar7 = 0;
LAB_104f4070:
    prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),uVar7);
    uVar7 = 0x122;
  }
  else {
    prime_b2y_lut_set_chroma_enable((uint32_t)param_1,0x0);
    prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),param_3[2]);
    iVar2 = param_3[2];
    if (iVar2 != 2) {
      if (iVar2 == 1) {
        uVar7 = 1;
      }
      else {
        if (iVar2 != 0) goto LAB_104f40b0;
        uVar7 = 0;
      }
      goto LAB_104f4070;
    }
    prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),1);
    uVar7 = 0x101;
  }
  prime_b2y_lut_set_reg_0e00_2(*(uint32_t *)(param_1 + 0x10),uVar7);
LAB_104f40b0:
  prime_b2y_lut_set_reg_0d00(*(uint32_t *)(param_1 + 0x10),0);
  prime_b2y_lut_set_reg_0d00_2(*(uint32_t *)(param_1 + 0x10),1,1);
  _cfg_18.uStack_18 = 0;
  _cfg_18.uStack_16 = 0;
  _cfg_18.uStack_14 = 0;
  _cfg_18.uStack_12 = 0;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0;
  _cfg_18.uStack_c = 0;
  _cfg_18.uStack_a = 0;
  prime_b2y_lut_set_reg_0d02(*(uint32_t *)(param_1 + 0x10),&_cfg_18.uStack_18,&_cfg_18.uStack_18);
  if (((*(char *)(param_3 + 0xe) != '\0') && (param_3[0x10] != 0)) && (param_3[0x11] != 0)) {
    prime_b2y_lut_set_reg_0d00(*(uint32_t *)(param_1 + 0x10), *(uint8_t *)(param_3 + 0xe));
    prime_b2y_lut_set_reg_0d00_2(*(uint32_t *)(param_1 + 0x10),*(uint16_t *)((int)param_3 + 0x3a),
                 *(uint16_t *)(param_3 + 0xf));
    prime_b2y_lut_set_reg_0d02((uint32_t)(*(uint32_t *)(param_1 + 0x10)),(ushort *)(param_3[0x10]),(ushort *)(param_3[0x11]));
  }
  set_irq_enable_bit(*(int *)(param_1 + 0x14),-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(*(uint32_t *)(param_1 + 0xc),1);
  prime_b2y_lut_set_reg_0000(*(uint32_t *)(param_1 + 0x10),1);
  prime_sensor_fe_set_reg_8100(*(uint32_t *)(param_1 + 0xc),1);
  return;
}
