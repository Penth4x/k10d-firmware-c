/* @k10d process_event_with_callback_10474134 @ 0x10474134
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object, invokes a virtual check, and executes a multi-step processing
 *   sequence if valid.
 * summary:
 *   The function fetches a pointer via call_subroutine_with_offset_c_104766ae and calls
 *   virtual slot 2 on the resulting object. If the check passes, it initializes a local
 *   object (cls_105ab468), calls sdfs_locked_find_first with parameters derived from the
 *   input struct, and conditionally calls validate_iso_code_string and
 *   copy_12_bytes_if_length_12. It returns a status code (0, 1, or 2) based on the success
 *   of these operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Instruction at (ram,0x1047415a) overlaps instruction at (ram,0x10474158)
    */

uint32_t process_event_with_callback_10474134(int param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  void *pvVar6;
  uint32_t *puVar7;
  uint32_t auStack_64[1];
  int iStack_4c;
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar7 = (uint32_t *)auStack_64;
  piVar1 = (int *)call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)param_2);
  if (piVar1 == (int *)0x0) {
    uVar4 = 1;
  }
  else {
    uVar4 = 1;
    iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    if (iVar2 == 0) {
      format_integer_as_four_digits_10477702(*(void **)(param_1 + 0x14),param_2);
      copy_string_to_offset_10477b94(*(void **)(param_1 + 0x14));
      uVar5 = *(uint32_t *)(param_1 + 0x14);
      uVar4 = dcf_ext_registry_get_instance();
      uVar4 = (uint32_t)(dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar4,param_3));
      FUN_104778ee((int)(uVar5), (int)(uVar4), (int)(3));
      _cfg_40.auStack_40[0] = 0;
      _cfg_40.auStack_40[1] = 0;
      sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
      _cfg_40.uStack_38 = 0;
      iStack_4c = 0;
      iVar2 = *(int *)(param_1 + 4);
      pvVar3 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
      uVar4 = FUN_10477aaa((int)(*(uint32_t *)(param_1 + 0x14)));
      *puVar7 = (uint32_t)(&_cfg_40.auStack_40[0]);
      iVar2 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)(iVar2), pvVar3, (void*)(uVar4), 0, *puVar7);
      if (iVar2 != 0) {
        iVar2 = validate_iso_code_string(*(uint32_t *)(param_1 + 0xc),&_cfg_40.cStack_28,(ushort *)0x0);
        if (iVar2 != 0) {
          copy_12_bytes_if_length_12(*(uint32_t *)(param_1 + 0x10),(void*)(&_cfg_40.cStack_28));
          pvVar6 = *(void **)(param_1 + 4);
          pvVar3 = (void *)FUN_10477a62((int)(*(uint32_t *)(param_1 + 0x10)));
          iStack_4c = sdfs_locked_remove((SdFsLocked *)(uintptr_t)(pvVar6), pvVar3);
        }
      }
      sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      if (iStack_4c == 0) {
        uVar4 = 1;
      }
      else {
        call_subroutine_with_offset_c_104766e4(*(uint32_t *)(param_1 + 8),param_2,param_3);
        uVar4 = FUN_10477a34((int)(*(uint32_t *)(param_1 + 0x10)));
        iVar2 = invoke_virtual_method_0x61001(param_1,uVar4,param_2);
        if (iVar2 == 0) {
          uVar4 = 2;
        }
        else {
          uVar4 = 0;
        }
      }
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
    }
  }
  return uVar4;
}
