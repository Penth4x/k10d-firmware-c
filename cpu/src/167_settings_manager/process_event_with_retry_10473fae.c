/* @k10d process_event_with_retry_10473fae @ 0x10473fae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event object, retrying a core operation in a loop until it succeeds or a
 *   failure handler is invoked.
 * summary:
 *   The function retrieves an object via call_subroutine_with_offset_c_104766ae and checks
 *   a virtual method (slot 2). If the check passes, it initializes a local object
 *   (cls_105ab468) and enters a loop calling sdfs_locked_find_first and
 *   sdfs_locked_find_next. If the operation fails (iVar2 != 0), it attempts recovery
 *   via validate_iso_code_string and sdfs_locked_remove. On persistent failure,
 *   it calls invoke_virtual_method_0x61001 and returns a status code (0, 1, or 2). It
 *   cleans up local resources before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Instruction at (ram,0x10473fd4) overlaps instruction at (ram,0x10473fd2)
    */

uint32_t process_event_with_retry_10473fae(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  uint32_t uVar4;
  int iVar5;
  uint32_t uVar6;
  void *pvVar7;
  uint32_t *puVar8;
  uint32_t auStack_64[1];
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar8 = (uint32_t *)auStack_64;
  piVar1 = (int *)call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)param_2);
  if (piVar1 == (int *)0x0) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0;
    iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    if (iVar2 == 0) {
      format_integer_as_four_digits_10477702(*(void **)(param_1 + 0x14),param_2);
      copy_string_to_offset_10477b94(*(void **)(param_1 + 0x14));
      write_field_at_offset_0x1a(*(uint32_t *)(param_1 + 0x14));
      _cfg_40.auStack_40[0] = 0;
      _cfg_40.auStack_40[1] = 0;
      sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
      _cfg_40.uStack_38 = 0;
      iVar2 = *(int *)(param_1 + 4);
      pvVar3 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
      uVar4 = FUN_10477aaa((int)(*(uint32_t *)(param_1 + 0x14)));
      *puVar8 = (uint32_t)(&_cfg_40.auStack_40[0]);
      iVar2 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar2), pvVar3, (void*)(uVar4), 0, *puVar8);
      if (iVar2 != 0) {
        iVar2 = 1;
        do {
          iVar5 = validate_iso_code_string(*(uint32_t *)(param_1 + 0xc),&_cfg_40.cStack_28,(ushort *)0x0);
          if (iVar5 != 0) {
            copy_12_bytes_if_length_12(*(uint32_t *)(param_1 + 0x10),(void*)(&_cfg_40.cStack_28));
            pvVar7 = *(void **)(param_1 + 4);
            pvVar3 = (void *)FUN_10477a62((int)(*(uint32_t *)(param_1 + 0x10)));
            iVar2 = sdfs_locked_remove((SdFsLocked *)(uintptr_t)(pvVar7), pvVar3);
          }
          iVar5 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
        } while ((iVar5 != 0) && (iVar2 == 1));
        if (iVar2 == 0) {
          uVar6 = 1;
        }
        else {
          call_subroutine_with_offset_c_104766d2(*(uint32_t *)(param_1 + 8),param_2);
          uVar6 = FUN_10477a34((int)(*(uint32_t *)(param_1 + 0x10)));
          iVar2 = invoke_virtual_method_0x61001(param_1,uVar6,param_2);
          if (iVar2 == 0) {
            uVar6 = 2;
          }
          else {
            uVar6 = 0;
          }
        }
      }
      sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
    }
  }
  return uVar6;
}
