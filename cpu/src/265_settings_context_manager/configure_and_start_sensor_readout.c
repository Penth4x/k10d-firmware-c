/* @k10d configure_and_start_sensor_readout @ 0x1050133c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Configures sensor/AFE parameters from a struct, toggles control lines, waits for ready,
 *   and initiates readout.
 * summary:
 *   The function writes a series of configuration values from param_2 into an object
 *   pointed to by *(param_1+0x14) via a sequence of setter calls. It then manipulates
 *   control signals on *(param_1+0x14)+0x10 and +0x11, including toggling bits and polling
 *   status functions (0x1045318c, 0x1045312e) in loops until specific conditions are met.
 *   Finally, it calls aeev_set_irq_enable_bit and aeev_set_irq_mask_by_channel with various
 *   constants, likely setting up DMA or interrupt contexts, and ends with a final enable
 *   call. The pattern of configuring parameters, waiting for hardware readiness, and
 *   starting a process is consistent with initiating a sensor readout or similar hardware
 *   operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"
#include "ae_ev_offset_control_ops.h"

void configure_and_start_sensor_readout(int param_1,uint32_t *param_2)

{
  int iVar1;
  
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff2,0x4000);
  prime_jpeg_dma_10453098((PrimeJpegCodecDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)),((uint)param_2[4] >> 9 & 0xffff) + 1 & 0xffff);
  prime_jpeg_dma_104530cc((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(*param_2));
  prime_jpeg_dma_1045302c((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[1]));
  prime_jpeg_dma_10453050((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[2]));
  prime_jpeg_dma_10453074((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[3]));
  prime_jpeg_dma_10452f92((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 5)));
  prime_jpeg_dma_10452fb4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)((int)(uint)*(ushort *)(param_2 + 5) >> 1));
  prime_jpeg_dma_10452fd6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 5)));
  prime_jpeg_dma_10452ff8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)((int)param_2 + 0x16)));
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
  prime_jpeg_if_104531a2((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  prime_jpeg_core_104534a8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_104533bc((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_104533f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_10453384((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_1045342e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453698((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(2));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff0,0xe0);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0xa000);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0x1f);
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),1);
  return;
}
