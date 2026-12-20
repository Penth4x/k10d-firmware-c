/* @k10d update_state_on_mismatch @ 0x10476e0c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Compares a stored 16-bit field against a computed value and triggers a state transition
 *   sequence if they differ.
 * summary:
 *   The function reads a 16-bit value from offset 0x2c of the object in param_1 and
 *   compares it to the result of a helper call on param_2. If they do not match, it calls
 *   iterate_and_invoke_slot_two, updates the field, initializes a local object, and enters
 *   a loop calling allocate_and_link_event_object and sdfs_locked_find_next until a
 *   success condition is met. It then finalizes with sdfs_locked_find_close and
 *   iterate_and_process_range_items. The specific camera subsystem is not identifiable from
 *   the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

uint32_t update_state_on_mismatch(int param_1,uint32_t param_2)

{
  ushort uVar1;
  uint uVar2;
  uint16_t uVar5;
  void *pvVar3;
  int iVar4;
  uint32_t *puVar6;
  uint32_t auStack_5c[1];
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar6 = (uint32_t *)auStack_5c;
  uVar1 = *(ushort *)(param_1 + 0x2c);
  uVar2 = FUN_10477a34((int)(param_2));
  if (uVar1 != uVar2) {
    iterate_and_invoke_slot_two(param_1);
    uVar5 = FUN_10477a34((int)(param_2));
    *(uint16_t *)(param_1 + 0x2c) = uVar5;
    _cfg_40.auStack_40[0] = 0;
    _cfg_40.auStack_40[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
    _cfg_40.uStack_38 = 0;
    pvVar3 = (void *)FUN_104779aa((int)(param_2));
    iVar4 = *(int *)(param_1 + 4);
    *puVar6 = (uintptr_t)(&_cfg_40.auStack_40[0]);
    iVar4 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar4)), (void *)(pvVar3), (char *)(uRam8000ff2c), (uint32_t)(0), (uint32_t)(*puVar6));
    if (iVar4 != 0) {
      do {
        allocate_and_link_event_object(param_1,&_cfg_40.cStack_28);
        iVar4 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      } while (iVar4 != 0);
    }
    sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
    iterate_and_process_range_items(param_1);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
  }
  return 1;
}
