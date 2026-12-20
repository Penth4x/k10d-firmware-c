/* @k10d process_event_with_retry_10474a2e @ 0x10474a2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event object with a retry loop, updating state and calling a final handler
 *   on success.
 * summary:
 *   The function validates the input object, initializes a local state structure, and
 *   enters a loop that repeatedly calls validate_iso_code_string and
 *   sdfs_locked_find_next. It updates a flag byte based on param_3 and calls
 *   sdfs_locked_set_attr during the loop. If the loop completes
 *   successfully, it calls invoke_virtual_method_0x62001 and sets the return value to 2,
 *   otherwise 1. It cleans up local resources before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Instruction at (ram,0x10474a58) overlaps instruction at (ram,0x10474a56)
    */

uint32_t process_event_with_retry_10474a2e(int param_1,int param_2,int param_3)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  uint32_t *puVar7;
  uint32_t auStack_68[1];
  uint32_t uStack_48;
  struct {   /* stock S0-0x40 .. S0-0x8: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar7 = (uint32_t *)auStack_68;
  uStack_48 = 1;
  iVar1 = call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)param_2);
  if (iVar1 != 0) {
    format_integer_as_four_digits_10477702(*(void **)(param_1 + 0x14),param_2);
    _cfg_40.auStack_40[0] = 0;
    _cfg_40.auStack_40[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28));
    _cfg_40.uStack_38 = 0;
    iVar6 = *(int *)(param_1 + 4);
    pvVar2 = (void *)FUN_104779aa((int)(*(uint32_t *)(param_1 + 0x10)));
    uVar3 = FUN_10477aaa((int)(*(uint32_t *)(param_1 + 0x14)));
    *puVar7 = (uintptr_t)(&_cfg_40.auStack_40[0]);
    iVar6 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar6)), (void *)(pvVar2), (char *)(uVar3), (uint32_t)(0), (uint32_t)(*puVar7));
    if (iVar6 != 0) {
      iVar6 = 1;
      do {
        iVar4 = validate_iso_code_string(*(uint32_t *)(param_1 + 0xc),&_cfg_40.cStack_28,(ushort *)0x0);
        if (iVar4 != 0) {
          copy_12_bytes_if_length_12(*(uint32_t *)(param_1 + 0x10), (char *)&_cfg_40.cStack_28);
          if (param_3 == 0) {
            bVar5 = _cfg_40.cStack_28.field_0xd & 0xfe;
          }
          else {
            bVar5 = _cfg_40.cStack_28.field_0xd | 1;
          }
          iVar6 = *(int *)(param_1 + 4);
          pvVar2 = (void *)FUN_10477a62((int)(*(uint32_t *)(param_1 + 0x10)));
          iVar6 = sdfs_locked_set_attr((SdFsLocked *)(uintptr_t)(iVar6), pvVar2, (uint)bVar5);
        }
        iVar4 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
      } while ((iVar4 != 0) && (iVar6 == 1));
      if (iVar6 != 0) {
        *(char *)(iVar1 + 0xc) = (char)param_3;
        uVar3 = FUN_10477a34((int)(*(uint32_t *)(param_1 + 0x10)));
        iVar1 = invoke_virtual_method_0x62001(param_1,uVar3,param_2);
        uStack_48 = 0;
        if (iVar1 == 0) {
          uStack_48 = 2;
        }
      }
    }
    sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 4)), &_cfg_40.auStack_40[0]);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_40.cStack_28), 2);
  }
  return uStack_48;
}
