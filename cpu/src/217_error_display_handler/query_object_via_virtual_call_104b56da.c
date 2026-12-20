/* @k10d query_object_via_virtual_call_104b56da @ 0x104b56da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

uint32_t query_object_via_virtual_call_104b56da(int *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes) */
    cls_105ab468 cStack_2c;  /* +0x00 */
    uint32_t uStack_c;  /* +0x20 */
  } _cfg_2c;
  
  _cfg_2c.uStack_c = 0;
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c));
  *param_2 = 0;
  iVar2 = *(int *)*param_1;
  iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                    (*param_1 + (int)((vtbl_entry*)(iVar2))[5].adj,param_1 + 1,1,&_cfg_2c.uStack_c);
  if (iVar2 == 0) {
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
    uVar1 = 0;
  }
  else {
    iVar2 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)((void *)*param_1), param_1 + 1, &_cfg_2c.cStack_2c);
    if (iVar2 == 0) {
      iVar2 = *(int *)*param_1;
      (((vtbl_entry*)(iVar2))[6].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[6].adj,_cfg_2c.uStack_c);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
      uVar1 = 0;
    }
    else {
      *param_2 = _cfg_2c.cStack_2c.field_0x10;
      iVar2 = *(int *)*param_1;
      (((vtbl_entry*)(iVar2))[6].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[6].adj,_cfg_2c.uStack_c);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
      uVar1 = 1;
    }
  }
  return uVar1;
}
