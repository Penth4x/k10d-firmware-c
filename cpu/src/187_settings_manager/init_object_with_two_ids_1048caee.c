/* @k10d init_object_with_two_ids_1048caee @ 0x1048caee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_object_with_two_ids_1048caee(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x18 .. SP-0x8 (0x10 bytes) */
    uint32_t uStack_18;  /* +0x00 */
    uint32_t auStack_14[3];  /* +0x04 */
  } _cfg_18;
  
  uVar2 = select_buffer_by_index((char *)(*(uint32_t *)(param_1 + 0x1c)));
  *(uint32_t *)(param_1 + 4) = uVar2;
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  iVar1 = *(int *)(param_1 + 0x1c);
  iVar3 = 8;
  do {
    iVar4 = iVar3 + -4;
    *(uint32_t *)((int)_cfg_18.auStack_14 + iVar3) = *(uint32_t *)(iVar4 + iVar1 + 0x10);
    iVar3 = iVar4;
  } while (iVar4 != 0);
  _cfg_18.auStack_14[0] = *(uint32_t *)((int)_cfg_18.auStack_14 + 8);
  _cfg_18.uStack_18 = *(uint32_t *)((int)_cfg_18.auStack_14 + 4);
  iVar3 = 0;
  iVar1 = 0;
  uVar2 = return_first_word_1045c514(&_cfg_18.uStack_18);
  *(short *)(param_1 + 0x14) = (short)uVar2;
  free_heap_if_flagged_1045c402(&_cfg_18.uStack_18,2);
  iVar1 = *(int *)(param_1 + 0x1c);
  iVar3 = 8;
  do {
    iVar4 = iVar3 + -4;
    *(uint32_t *)((int)_cfg_18.auStack_14 + iVar3) = *(uint32_t *)(iVar4 + iVar1 + 0x10);
    iVar3 = iVar4;
  } while (iVar4 != 0);
  _cfg_18.auStack_14[0] = *(uint32_t *)((int)_cfg_18.auStack_14 + 8);
  _cfg_18.uStack_18 = *(uint32_t *)((int)_cfg_18.auStack_14 + 4);
  iVar3 = 0;
  uVar2 = read_struct_field_at_offset_4(&_cfg_18.uStack_18);
  *(short *)(param_1 + 0x16) = (short)uVar2;
  free_heap_if_flagged_1045c402(&_cfg_18.uStack_18,2);
  iVar3 = *(int *)(*(int *)(param_1 + 0x1c) + 0x18);
  uVar2 = (((vtbl_entry*)(iVar3))[4].fn)(*(int *)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar3))[4].adj);
  set_byte_at_offset_0x18(param_1,uVar2);
  (((vtbl_entry*)(*(int *)(param_1 + 0x20)))[2].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x20)))[2].adj + param_1);
  return;
}
