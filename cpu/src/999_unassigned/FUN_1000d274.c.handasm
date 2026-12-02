/* @k10d FUN_1000d274 @ 0x1000d274
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000d274(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  code *r12_in;
  uint uVar1;
  uintptr_t sp;
  uint32_t *puVar2;
  uint in_ps;
  uint32_t *in_usp;
  byte bVar3;
  byte bVar4;
  uint in_stack_0000000c;
  uint32_t in_stack_00000010;
  uint32_t uStack_4c;
  uint8_t *puStack_48;
  uint32_t uStack_44;
  uint8_t auStack_40 [16];
  uint32_t uStack_30;
  uint32_t uStack_2c;
  uint32_t uStack_28;
  uint32_t uStack_24;
  
  uVar1 = in_stack_0000000c;
  in_stack_0000000c = in_stack_0000000c ^ 0xf0000;
  if ((in_stack_0000000c & 0xf0000) == 0) {
    in_ps = in_ps & 0xffe0ffff | 0x1e0000;
  }
  bVar3 = (uVar1 & 0x10) != 0;
  bVar4 = 0;
  *(uint8_t *)(DAT_10011c60/*ROM*/ + 0x2f) = 0x1e;
  if ((uVar1 & 0x20) != 0) {
    in_stack_00000010 = *in_usp;
  }
  uStack_44 = _DAT_6a003774;
  puStack_48 = &DAT_6a003774;
  puVar2 = &uStack_4c;
  _DAT_6a003774 = auStack_40;
  uStack_4c = in_stack_00000010;
  uStack_30 = param_1;
  uStack_2c = param_2;
  uStack_28 = param_3;
  uStack_24 = param_4;
  (*r12_in)();
  **(uint32_t **)((int)puVar2 + 4) = *(uint32_t *)((int)puVar2 + 8);
  uVar1 = *(uint *)((int)puVar2 + 0x58) & 0x1f0030;
  if (uVar1 == 0x1f0030) {
    bVar4 = (bVar4 & 1) != 0;
    bVar3 = 0;
    *(uint8_t *)(DAT_10011c60/*ROM*/ + 0x2f) = 0x10;
  }
  *(uint32_t *)((int)puVar2 + 0x50) = *(uint32_t *)((int)puVar2 + 0x48);
  *(uint32_t *)((int)puVar2 + 0x4c) = *(uint32_t *)((int)puVar2 + 0x44);
  *(uint *)((int)puVar2 + 0x48) =
       in_ps & 0xffffffc0 | (uint)(bVar4 & 1) * 0x20 | (uint)(bVar3 & 1) * 0x10 |
       (uint)((int)(uVar1 - 0x1f0030) < 0) * 8 | (uint)(uVar1 == 0x1f0030) * 4 |
       (uint)SBORROW4(uVar1,0x1f0030) * 2 | (uint)(uVar1 < 0x1f0030);
  empty_lens_update_stub_10537076();
  return;
}
