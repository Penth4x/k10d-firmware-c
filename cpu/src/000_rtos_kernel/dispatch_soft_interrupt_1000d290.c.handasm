/* @k10d dispatch_soft_interrupt_1000d290 @ 0x1000d290
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_soft_interrupt_1000d290(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6,uint param_7,uint32_t param_8)

{
  code *r12_in;
  uint uVar1;
  uintptr_t sp;
  uint32_t *puVar2;
  uint in_ps;
  uint32_t *in_usp;
  byte bVar3;
  byte bVar4;
  uint32_t uStack_50;
  uint8_t *puStack_4c;
  uint32_t uStack_48;
  uint8_t auStack_44 [16];
  uint32_t uStack_34;
  uint32_t uStack_30;
  uint32_t uStack_2c;
  uint32_t uStack_28;
  
  bVar4 = 0;
  bVar3 = 0;
  *(uint8_t *)(DAT_10011c60/*ROM*/ + 0x2f) = 0x1e;
  if ((param_7 & 0x20) != 0) {
    param_8 = *in_usp;
  }
  uStack_48 = _DAT_6a003774;
  puStack_4c = &DAT_6a003774;
  puVar2 = &uStack_50;
  _DAT_6a003774 = auStack_44;
  uStack_50 = param_8;
  uStack_34 = param_1;
  uStack_30 = param_2;
  uStack_2c = param_3;
  uStack_28 = param_4;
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
