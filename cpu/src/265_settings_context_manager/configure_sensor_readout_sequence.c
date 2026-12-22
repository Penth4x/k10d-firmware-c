/* @k10d configure_sensor_readout_sequence @ 0x10500fe4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Initializes and sequences sensor/AFE control registers with timed delays and status
 *   polling.
 * summary:
 *   The function writes to a control block at param_1+0x1c, sets a state flag at
 *   param_1+0x3c, and then issues a long sequence of calls to functions in the
 *   0x10452xxx-0x10453xxx range using pointers from param_1+0x14 and param_1+0x18. It
 *   intersperses these with calls to aeev_set_irq_enable_bit and aeev_set_irq_mask_by_channel (likely
 *   delay or wait primitives) and includes polling loops on status functions (0x1045318c,
 *   0x1045312e). The pattern of register writes, delays, and status checks is
 *   characteristic of configuring a sensor or AFE readout pipeline.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"

uint32_t configure_sensor_readout_sequence(int param_1,void *param_2,uint32_t *param_3)

{
  int iVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  *(uint32_t *)(param_1 + 0x3c) = 2;
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452ce6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452f4a((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452e22((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452d86((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452eae((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff2,0x4000);
  prime_jpeg_dma_10453098((PrimeJpegCodecDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)),((uint)param_3[4] >> 9 & 0xffff) + 1 & 0xffff);
  prime_jpeg_dma_104530cc((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(*param_3));
  prime_jpeg_dma_10452f92((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_dma_10452fb4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_dma_10452fd6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_dma_10452ff8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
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
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff0,0xcc);
  prime_jpeg_core_1045342e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453698((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(2));
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0xa000);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0x33);
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),1);
  return 0;
}
