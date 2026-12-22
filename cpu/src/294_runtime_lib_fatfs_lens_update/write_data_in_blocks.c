/* @k10d write_data_in_blocks @ 0x105429e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 328 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after clear_lens_update_entry 0x105429bc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_transfer_ops.h"
int write_data_in_blocks(int param_1,int param_2,uint32_t *param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  void *pvVar5;
  uint *puVar6;
  /* stock frame offsets 0x48..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_48[2];
    uint uStack_40;
    int iStack_3c;
    uint uStack_38;
    uint uStack_34;
    uint uStack_30;
    int iStack_2c;
  } frame_;
  puVar6 = (uint *)frame_.auStack_48;
  frame_.uStack_30 = *(uint *)(param_1 + 0xc);
  iVar2 = 0;
  uVar3 = param_3[1];
  frame_.uStack_40 = param_3[2];
  uVar1 = unsigned_divide(frame_.uStack_40,frame_.uStack_30);
  iVar4 = uVar1 + *(int *)(param_1 + 0x38) + (param_2 + -2) * *(int *)(param_1 + 0x14);
  uVar1 = frame_.uStack_40 - uVar1 * frame_.uStack_30;
  pvVar5 = (void *)*param_3;
  frame_.uStack_38 = uVar1;
  if (uVar1 != 0) {
    if (uVar1 + uVar3 <= frame_.uStack_30) {
      *puVar6 = uVar3;
      puVar6[1] = uVar1;
      iVar2 = write_two_buffer_blocks(param_1,iVar4,iVar4,pvVar5,*puVar6,puVar6[1]);
      if (iVar2 == 0) {
        iVar4 = param_3[1];
      }
      else {
        iVar4 = 0;
      }
      *param_4 = iVar4;
      return iVar2;
    }
    frame_.iStack_3c = frame_.uStack_30 - uVar1;
    *puVar6 = frame_.iStack_3c;
    puVar6[1] = frame_.uStack_38;
    iVar2 = write_two_buffer_blocks(param_1,iVar4,iVar4,pvVar5,*puVar6,puVar6[1]);
    if (iVar2 < 0) {
      *param_4 = 0;
      return iVar2;
    }
    uVar3 = uVar3 - frame_.iStack_3c;
    pvVar5 = (void *)((int)pvVar5 + frame_.iStack_3c);
    iVar4 = iVar4 + 1;
  }
  uVar1 = unsigned_divide(uVar3,frame_.uStack_30);
  frame_.uStack_34 = uVar1;
  if (uVar1 != 0) {
    *puVar6 = (uint)&frame_.iStack_2c;
    iVar2 = transfer_data_via_virtual_method(param_1,iVar4,uVar1,(int)pvVar5,(int *)*puVar6);
    uVar3 = uVar3 - frame_.uStack_30 * frame_.iStack_2c;
    if (iVar2 < 0) {
      *param_4 = param_3[1] - uVar3;
      return iVar2;
    }
    iVar4 = iVar4 + frame_.uStack_34;
    pvVar5 = (void *)((int)pvVar5 + frame_.uStack_30 * frame_.iStack_2c);
  }
  if (uVar3 != 0) {
    *puVar6 = uVar3;
    puVar6[1] = 0;
    iVar2 = write_two_buffer_blocks(param_1,iVar4,iVar4,pvVar5,*puVar6,puVar6[1]);
    if (iVar2 == 0) {
      uVar3 = 0;
    }
  }
  *param_4 = param_3[1] - uVar3;
  return iVar2;
}
