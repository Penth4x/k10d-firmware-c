/* @k10d process_object_via_virtual_call @ 0x10475560
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

uint32_t process_object_via_virtual_call(int param_1,uint32_t param_2,uint16_t *param_3)

{
  int *piVar1;
  uint32_t uVar2;
  void *pvVar3;
  int iVar4;
  void *pvVar5;
  uint32_t uVar6;
  int iVar7;
  struct {   /* stock frame layout: SP-0x38 .. SP-0x8 (0x30 bytes) */
    cls_105ab468 cStack_38;  /* +0x00 */
    uint16_t auStack_18[3];  /* +0x20 */
    uint8_t _pad_26[1];  /* +0x26 */
    uint8_t auStack_11[9];  /* +0x27 */
  } _cfg_38;
  
  uVar6 = 0;
  piVar1 = (int *)call_helper_with_offset_pointer_104752e2(param_1,(uint32_t)param_2);
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    copy_8_byte_block_if_valid(param_1 + 0x2c,(void*)(uVar2));
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_38.cStack_38));
    pvVar5 = *(void **)(param_1 + 4);
    pvVar3 = (void *)FUN_104779aa((int)(param_1 + 0x2c));
    iVar4 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(pvVar5), pvVar3, &_cfg_38.cStack_38);
    if (iVar4 != 0) {
      iVar4 = 8;
      do {
        iVar7 = iVar4 + -1;
        *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + 7) =
             *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + -0xd);
        iVar4 = iVar7;
      } while (iVar7 != 0);
      iVar4 = 8;
      do {
        iVar7 = iVar4 + -1;
        *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + -1) = *(uint8_t *)((int)_cfg_38.auStack_18 + iVar4 + 7)
        ;
        iVar4 = iVar7;
      } while (iVar7 != 0);
      calendar_date_copy(param_3,_cfg_38.auStack_18);
      calendar_date_delete(_cfg_38.auStack_18,2);
      uVar6 = 1;
    }
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_38.cStack_38), 2);
  }
  return uVar6;
}
