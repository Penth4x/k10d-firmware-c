/* @k10d poll_status_and_dispatch_event_104cc18c @ 0x104cc18c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_status_and_dispatch_event_104cc18c(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint uStack_c;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
  iVar2 = playback_catalog_init_evt_ctx((PlaybackImageCatalog *)(uintptr_t)(*(uint *)(param_1 + 0x48)),0x18 + (uint32_t)param_1,(uint)*(ushort *)(param_1 + 0x9e),(int *)(*(uint *)(param_1 + 0x98)));
  if (iVar2 != 0) {
    uStack_c = 0;
    while( true ) {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), uStack_c);
      if ((uStack_c & 0xe000000) != 0) break;
      if ((uStack_c & 0x1000000) != 0) {
        *(uint32_t *)(param_1 + 0x214) = 0xb;
        *(uint32_t *)(param_1 + 0x210) = 0xc000f;
        iVar2 = **(int **)(param_1 + 0x1c);
        (((vtbl_entry*)(iVar2))[2].fn)
                  ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[2].adj,0xc000f,0xb);
      }
    }
    uVar3 = uStack_c & 0x8000000;
    if ((*(int *)(param_1 + 0x40) != 0) && (iVar2 = playback_catalog_reset_and_check((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48))), iVar2 != 0)) {
      if (uVar3 == 0) {
        uVar1 = 1;
      }
      else {
        uVar1 = 2;
      }
      goto LAB_104cc280;
    }
  }
  uVar1 = 0;
LAB_104cc280:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc000f;
  return;
}
