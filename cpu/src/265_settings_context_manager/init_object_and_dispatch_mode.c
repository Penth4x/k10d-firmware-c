/* @k10d init_object_and_dispatch_mode @ 0x10501252
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object's sub-structure and flag, then invokes a series of methods on a
 *   sub-object and dispatches a mode value based on input parameters.
 * summary:
 *   The function calls set_pointer_and_clear_flag to initialize a sub-structure at offset
 *   0x1c, sets a flag at offset 0x3c to 1, and then invokes six functions at fixed
 *   addresses using the pointer at offset 0x14 as the first argument. It evaluates fields
 *   at offsets 0x20 and 0x18 of param_3 to determine a mode value (0, 1, or 2) which is
 *   passed to a function at 0x10452bc4. Finally, it calls
 *   configure_and_start_sensor_readout with the original parameters. The pattern suggests a
 *   state machine or object initialization sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"
#include "async_listener_slot.h"

uint32_t init_object_and_dispatch_mode(int param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  *(uint32_t *)(param_1 + 0x3c) = 1;
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452ce6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452f4a((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452e22((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452d86((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452eae((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  if (*(int *)((int)param_3 + 0x20) == 1) {
    if (*(int *)((int)param_3 + 0x18) == 1) {
      prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
      uVar1 = 1;
    }
    else {
      if (*(int *)((int)param_3 + 0x18) != 2) goto LAB_1050132a;
      prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(3));
      uVar1 = 1;
    }
  }
  else {
    if ((*(int *)((int)param_3 + 0x20) != 2) || (*(int *)((int)param_3 + 0x18) != 2)) {
LAB_1050132a:
      toggle_pointer_field_flags(param_1);
      return 0;
    }
    prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
    uVar1 = 2;
  }
  prime_jpeg_dma_10452bc4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(uVar1));
  configure_and_start_sensor_readout(param_1,param_3);
  return 0;
}
