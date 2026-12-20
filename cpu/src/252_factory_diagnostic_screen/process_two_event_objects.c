/* @k10d process_two_event_objects @ 0x104e5488
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Processes two sequential event objects by constructing them, dispatching virtual calls,
 *   and updating counters.
 * summary:
 *   The function constructs two temporary objects (auStack_48 and auStack_28) and uses
 *   sdfs_locked_stat to process data from param_1. It performs virtual
 *   dispatches on objects retrieved via insert_node_into_array and stored in param_1+0x48.
 *   It increments counters in param_2 and param_3 and calls cleanup functions like
 *   invoke_virtual_slot_14_104e6148 and invoke_virtual_slot_14_104e612e. The specific
 *   camera subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Restarted to delay deadcode elimination for space: ram */

bool process_two_event_objects(int param_1,int *param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  void *pvVar3;
  uint uVar4;
  uint32_t uVar5;
  bool bVar6;
  char acStack_88 [64];
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    cls_105ab468 cStack_48;  /* +0x00 */
    cls_105ab468 cStack_28;  /* +0x20 */
  
  uint8_t tail_[28];
} _cfg_48;
  
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_48));
  bVar6 = false;
  copy_null_terminated_string((void *)(acStack_88),(void *)(pvRam80010bb8));
  copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc4));
  copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bbc));
  iVar1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x4c)), acStack_88, &_cfg_48.cStack_48);
  if (iVar1 != 0) {
    uVar2 = allocate_queue_slot(param_1);
    pvVar3 = (void *)insert_node_into_array(param_1,100, uVar2);
    *param_2 = *param_2 + 1;
    (((vtbl_entry*)(*(int *)((int)pvVar3 + 0x18)))[8].fn)
              ((int)((vtbl_entry*)(*(int *)((int)pvVar3 + 0x18)))[8].adj + (int)pvVar3,pvRam80010bbc);
    copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc8));
    copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc0));
    invoke_virtual_slot_14_104e6148((void *)param_1,pvVar3);
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_28));
    iVar1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x4c)), acStack_88, &_cfg_48.cStack_28);
    bVar6 = iVar1 != 0;
    if (bVar6) {
      uVar4 = allocate_queue_slot(param_1);
      iRam80010b74 = uVar4 + 100;
      uVar5 = (uintptr_t)(allocate_and_link_entry(param_1,uVar2 + 100, uVar4));
      *(uint32_t *)(param_1 + 0x48) = uVar5;
      *param_3 = *param_3 + 1;
      increment_field_at_offset_0x18(param_1);
      iVar1 = *(int *)(*(int *)(param_1 + 0x48) + 0x18);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar1))[8].adj,pvRam80010bc0);
      invoke_virtual_slot_14_104e612e((void *)param_1,*(int *)(param_1 + 0x48));
      FUN_104e62b2((int)(pvVar3), (int)(*(uint32_t *)(param_1 + 0x48)));
    }
    FUN_104e62b2((int)(**(uint32_t **)(param_1 + 0x40)), (int)(pvVar3));
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_28), 2);
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_48), 2);
  return bVar6;
}
