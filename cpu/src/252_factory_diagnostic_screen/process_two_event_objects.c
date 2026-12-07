/* @k10d process_two_event_objects @ 0x104e5488
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Processes two sequential event objects by constructing them, dispatching virtual calls,
 *   and updating counters.
 * summary:
 *   The function constructs two temporary objects (auStack_48 and auStack_28) and uses
 *   call_with_offset_lock_1048101c to process data from param_1. It performs virtual
 *   dispatches on objects retrieved via insert_node_into_array and stored in param_1+0x48.
 *   It increments counters in param_2 and param_3 and calls cleanup functions like
 *   invoke_virtual_slot_14_104e6148 and invoke_virtual_slot_14_104e612e. The specific
 *   camera subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Restarted to delay deadcode elimination for space: ram */

bool process_two_event_objects(int param_1,int *param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  void *pvVar3;
  uint uVar4;
  uint32_t uVar5;
  uintptr_t sp;
  bool bVar6;
  char acStack_88 [64];
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    cls_105ab468 cStack_48;  /* +0x00 */
    cls_105ab468 cStack_28;  /* +0x20 */
  } _cfg_48;
  
  cls_105ab468_new(&_cfg_48.cStack_48);
  bVar6 = false;
  copy_null_terminated_string((void *)(acStack_88),(void *)(pvRam80010bb8));
  copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc4));
  copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bbc));
  iVar1 = call_with_offset_lock_1048101c(*(void **)(param_1 + 0x4c),acStack_88,&_cfg_48.cStack_48);
  if (iVar1 != 0) {
    uVar2 = allocate_queue_slot(param_1);
    pvVar3 = (void *)insert_node_into_array(param_1,100, (uint32_t)param_3);
    *param_2 = *param_2 + 1;
    (((vtbl_entry*)(*(int *)((int)pvVar3 + 0x18)))[8].fn)
              ((int)((vtbl_entry*)(*(int *)((int)pvVar3 + 0x18)))[8].adj + (int)pvVar3,pvRam80010bbc);
    copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc8));
    copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc0));
    invoke_virtual_slot_14_104e6148((void *)param_1,pvVar3);
    cls_105ab468_new(&_cfg_48.cStack_28);
    iVar1 = call_with_offset_lock_1048101c(*(void **)(param_1 + 0x4c),acStack_88,&_cfg_48.cStack_28);
    bVar6 = iVar1 != 0;
    if (bVar6) {
      uVar4 = allocate_queue_slot(param_1);
      iRam80010b74 = uVar4 + 100;
      uVar5 = (uintptr_t)(allocate_and_link_entry(param_1,uVar2 + 100, (uint32_t)param_3));
      *(uint32_t *)(param_1 + 0x48) = uVar5;
      *param_3 = *param_3 + 1;
      increment_field_at_offset_0x18(param_1);
      iVar1 = *(int *)(*(int *)(param_1 + 0x48) + 0x18);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar1))[8].adj,pvRam80010bc0);
      invoke_virtual_slot_14_104e612e((void *)param_1,*(int *)(param_1 + 0x48));
      (*(code *)0x104e62b2/*ROM*/)(pvVar3,*(uint32_t *)(param_1 + 0x48));
    }
    (*(code *)0x104e62b2/*ROM*/)(**(uint32_t **)(param_1 + 0x40),pvVar3);
    cls_105ab468_delete(&_cfg_48.cStack_28,2);
  }
  cls_105ab468_delete(&_cfg_48.cStack_48,2);
  return bVar6;
}
