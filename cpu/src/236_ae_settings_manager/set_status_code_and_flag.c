/* @k10d set_status_code_and_flag @ 0x104cc3e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void set_status_code_and_flag(int param_1)

{
  int iVar1;
  
  iVar1 = playback_catalog_read_buffered_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0xa8));
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    iVar1 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    if ((iVar1 == 0) && (iVar1 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar1 != 0)
       ) {
      *(uint32_t *)(param_1 + 0x214) = 3;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x214) = 1;
  }
  *(uint32_t *)(param_1 + 0x210) = 0xc0011;
  return;
}
