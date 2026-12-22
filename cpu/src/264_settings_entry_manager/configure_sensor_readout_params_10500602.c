/* @k10d configure_sensor_readout_params_10500602 @ 0x10500602
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"
#include "ae_ev_offset_control_ops.h"

void configure_sensor_readout_params_10500602(int param_1,uint32_t *param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar2 = (uint)param_2[6] >> 9 & 0xffff;
  if (0x7fff < uVar2) {
    uVar2 = 0x7fff;
  }
  prime_jpeg_dma_10453098((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(uVar2));
  prime_jpeg_dma_1045302c((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(*param_2));
  prime_jpeg_dma_10453050((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[1]));
  prime_jpeg_dma_10453074((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[2]));
  prime_jpeg_dma_104530cc((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[3]));
  prime_jpeg_dma_10452f92((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_jpeg_dma_10452fb4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)((int)(uint)*(ushort *)(param_2 + 4) >> 1));
  prime_jpeg_dma_10452fd6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_jpeg_dma_10452ff8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)((int)param_2 + 0x12)));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 != 0) {
    iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x10),1);
  iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 == 0) {
    iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_104531a2((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  prime_jpeg_core_104534a8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453384((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  if (param_2[10] == 1) {
    uVar3 = 1;
  }
  else {
    uVar3 = 2;
  }
  prime_jpeg_core_104532f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(uVar3));
  prime_jpeg_core_1045342e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  initialize_white_balance_tables(param_1,param_2[8]);
  prime_jpeg_core_104535dc((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(*(uint16_t *)(param_2 + 5)));
  if (*(char *)(param_2 + 9) == '\0') {
    prime_jpeg_core_10453606((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(*(uint16_t *)((int)param_2 + 0x12)));
    iVar1 = *(int *)(param_1 + 0x14);
    uVar2 = (uint)*(ushort *)(param_2 + 4);
  }
  else {
    iVar1 = prime_jpeg_dma_10452d50((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
    if (iVar1 == 1) {
      uVar2 = 2;
    }
    else {
      iVar1 = prime_jpeg_dma_10452d50((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
      if (iVar1 == 2) {
        uVar2 = 4;
      }
      else {
        iVar1 = prime_jpeg_dma_10452d50((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
        uVar2 = 8;
        if (iVar1 != 3) {
          uVar2 = 1;
        }
      }
    }
    prime_jpeg_core_10453606((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(*(ushort *)((int)param_2 + 0x12) / uVar2));
    iVar1 = *(int *)(param_1 + 0x14);
    uVar2 = *(ushort *)(param_2 + 4) / uVar2;
  }
  prime_jpeg_core_10453630((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(iVar1 + 0x11)), (uint32_t)(uVar2));
  prime_jpeg_core_104533f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(*(char *)(param_2 + 0xb) != '\0'));
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0x2000);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0xff);
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),1);
  return;
}
