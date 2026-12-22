/* @k10d call_function_with_offset_0x14 @ 0x10501594
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"

void call_function_with_offset_0x14(int param_1)

{
  prime_jpeg_dma_104530a8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
  return;
}
