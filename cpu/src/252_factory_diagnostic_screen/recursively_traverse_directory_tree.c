/* @k10d recursively_traverse_directory_tree @ 0x104e5918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Type propagation algorithm not settling */

uint32_t recursively_traverse_directory_tree(int param_1,char *param_2,int param_3,int *param_4,int *param_5)

{
  struct {   /* stock SP-0x4c .. SP-0x14: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t uStack_4c;
    uint32_t uStack_48;
    uint8_t uStack_44;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_34;
  } _cfg_4c;
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint32_t *puVar6;
  uint32_t auStack_18c[1];
  uint uStack_170;
  char acStack_14c [256];
  uint32_t auStack_14[2];
  uint16_t uStack_a;
  
  puVar6 = (uint32_t *)auStack_18c;
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + 1;
  iVar1 = count_string_bytes(param_2);
  iVar3 = iVar1;
  if (iVar1 < 0x100) {
    while (iVar3 != 0) {
      acStack_14c[iVar3 + -1] = param_2[iVar3 + -1];
      iVar3 = iVar3 + -1;
    }
    fill_byte_array(acStack_14c + iVar1,0,0x100 - iVar1);
    acStack_14c[iVar1] = '\\';
    _cfg_4c.uStack_4c = 0;
    _cfg_4c.uStack_48 = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_4c.cStack_34));
    _cfg_4c.uStack_44 = 0;
    auStack_14[0] = 0;
    uStack_170 = 0;
    (*(int *)&auStack_14[1]) = 0;
    if (*(int *)(param_1 + 0x38) < *(int *)(param_1 + 0x34)) {
      iVar3 = *(int *)(param_1 + 0x4c);
      *puVar6 = (uintptr_t)(&_cfg_4c.uStack_4c);
      iVar3 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar3)), (void *)(param_2), (char *)(uRam80010b98), (uint32_t)(1), (uint32_t)(*puVar6));
      if (iVar3 == 1) {
        do {
          uStack_a = 0;
          uVar2 = (uintptr_t)&_cfg_4c.cStack_34;
          iVar3 = chain_two_helper_calls_104e58d4(param_1,(void *)uVar2,&uStack_a);
          if (iVar3 == 1) {
            uVar4 = allocate_queue_slot(param_1);
            if (uVar4 == 0xffffffff) break;
            auStack_14[0] = auStack_14[0] + 1;
            if (uStack_170 == 0) {
              uStack_170 = uVar4;
            }
            piVar5 = (int *)insert_node_into_array(param_1,param_3,uVar4);
            *(uint16_t *)(piVar5 + 5) = uStack_a;
            *piVar5 = uVar4 + 100;
            (((vtbl_entry*)(piVar5[6]))[8].fn)((int)((vtbl_entry*)(piVar5[6]))[8].adj + (int)piVar5,uVar2);
            invoke_virtual_slot_14_104e6148((void *)param_1,piVar5);
            insert_sorted_list_entry((void *)param_1,auStack_14[0],uVar4,(int *)&auStack_14[1]);
            iVar3 = count_string_bytes((char *)uVar2);
            fill_byte_array(acStack_14c + iVar1 + 1,0,0xff - iVar1);
            while (iVar3 != 0) {
              iVar3 = iVar3 + -1;
              (acStack_14c + iVar1 + 1)[iVar3] = *(char *)(uVar2 + iVar3);
            }
            *puVar6 = (uintptr_t)((int *)&auStack_14[1]);
            iVar3 = recursively_traverse_directory_tree(param_1,acStack_14c,uVar4,(int *)&auStack_14[0],(int *)*puVar6);
            if (iVar3 == 0) break;
          }
          iVar3 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 0x4c)), &_cfg_4c.uStack_4c);
        } while (iVar3 != 0);
        sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 0x4c)), &_cfg_4c.uStack_4c);
      }
    }
    empty_noop_stub_104e6164(param_1,uStack_170,auStack_14[0]);
    *param_4 = *param_4 + auStack_14[0];
    *param_5 = *param_5 + (*(int *)&auStack_14[1]);
    process_pending_event_list((void *)param_1,param_3,uStack_170,auStack_14[0]);
    *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + -1;
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_4c.cStack_34), 2);   /* fp-8 + (-0x2c) = fp-0x34, the object built above */
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
