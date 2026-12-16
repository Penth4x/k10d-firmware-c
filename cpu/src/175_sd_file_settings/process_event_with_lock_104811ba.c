/* @k10d process_event_with_lock_104811ba @ 0x104811ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 175_sd_file_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t process_event_with_lock_104811ba(int param_1,void *param_2,char *param_3,void *param_4,int param_5)

{
  int iVar1;
  uint32_t uVar2;
  uintptr_t sp;
  uint32_t *puVar3;
  uint32_t auStack_64[1];
  struct {   /* stock S0-0x40 .. S0-0x8: the 0x18-byte record dispatch_param_if_valid fills, then the 0x20 object */
    uint32_t auStack_40[2];
    uint8_t uStack_38;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_28;
  } _cfg_40;
  
  puVar3 = (uint32_t *)auStack_64;
  uVar2 = 0;
  call_kernel_with_short_id((uint32_t *)(param_1 + 0xc));
  _cfg_40.auStack_40[0] = 0;
  _cfg_40.auStack_40[1] = 0;
  cls_105ab468_new(&_cfg_40.cStack_28);
  _cfg_40.uStack_38 = 0;
  *puVar3 = (uintptr_t)(&_cfg_40.auStack_40[0]);
  iVar1 = dispatch_param_if_valid(param_1,param_2,param_3,0,(uint32_t *)*puVar3);
  if (iVar1 != 0) {
    copy_struct_with_offset(param_5,&_cfg_40.cStack_28);
    uVar2 = 1;
    if ((_cfg_40.cStack_28.field_0xd & 1) == 0) {
      uVar2 = 2;
    }
    uVar2 = query_and_store_result(*(uint32_t *)(param_1 + 8),_cfg_40.auStack_40[1],uVar2,param_4);
    clear_pointer_if_set(param_1,&_cfg_40.auStack_40[0]);
  }
  check_kernel_call_success_10459d88((uint32_t *)(param_1 + 0xc));
  cls_105ab468_delete(&_cfg_40.cStack_28,2);
  return uVar2;
}
