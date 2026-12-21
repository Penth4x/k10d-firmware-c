/* @k10d playback_catalog_reset_and_check @ 0x104be7e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object via three helper calls and returns a status based on a flag byte.
 * summary:
 *   Calls playback_catalog_clear_cache_table, then initialize_three_block_struct with a pointer
 *   calculated from param_1 and an offset stored at param_1+0x8d0. Calls
 *   playback_catalog_scan_media_entries with param_1, 0, and -1. If the byte at param_1+0xeba2 is
 *   zero, returns 1; otherwise calls playback_catalog_bind_slot with param_1 and two 16-bit
 *   values from param_1+0xeba4 and returns its result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t playback_catalog_reset_and_check(int param_1)

{
  uint32_t uVar1;
  
  playback_catalog_clear_cache_table((uint32_t)param_1);
  initialize_three_block_struct((uint16_t *)(param_1 + 0x15e4 + *(int *)(param_1 + 0x8d0) * 0xb34));
  playback_catalog_scan_media_entries(param_1,0,0xffffffff);
  if (*(char *)(param_1 + 0xeba2) == '\0') {
    uVar1 = 1;
  }
  else {
    uVar1 = playback_catalog_bind_slot(param_1,*(uint16_t *)(param_1 + 0xeba4),*(uint16_t *)(param_1 + 0xeba6)
                        );
  }
  return uVar1;
}
