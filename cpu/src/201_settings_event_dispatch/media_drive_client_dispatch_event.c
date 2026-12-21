/* @k10d media_drive_client_dispatch_event @ 0x1049888c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 201_settings_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a semaphore, retrieves an object pointer, invokes a virtual method on it, and
 *   signals completion.
 * summary:
 *   The function synchronizes using twai_sem_obj and sig_sem_obj on a semaphore at offset
 *   0x18. It calls media_root_mgr_get_instance to get a base pointer, dereferences offset 4
 *   to get an object, and performs a virtual call to slot 0x9c/8 (slot 19) passing the
 *   object, param_1, and a value from param_1+4. It also calls eventflag_clr_flg and
 *   twai_flg_obj to manage flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "media_root_mgr.h"
#include "fat_drive_desc.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint8_t media_drive_client_dispatch_event(int param_1)

{
  int iVar1;
  int *piVar2;
  uint8_t auStack_e[2];
  
  twai_sem_obj((uint32_t *)(param_1 + 0x18),(int)(_DAT_105a2bf0/*ROM*/));
  fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(&auStack_e[0]));
  iVar1 = media_root_mgr_get_instance();
  piVar2 = *(int **)(iVar1 + 4);
  eventflag_clr_flg((uint32_t *)(param_1 + 8),4);
  iVar1 = *piVar2;
  (((vtbl_entry*)(iVar1))[19].fn)
            ((int)piVar2 + (int)((vtbl_entry*)(iVar1))[19].adj,param_1,*(uint32_t *)(param_1 + 4),
             &auStack_e[0]);
  twai_flg_obj((uint32_t *)(param_1 + 8),4,(void *)0x0,_DAT_105a2af0/*ROM*/);
  sig_sem_obj((uint32_t *)(param_1 + 0x18));
  fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(&auStack_e[0]), 2);
  return auStack_e[1];
}
