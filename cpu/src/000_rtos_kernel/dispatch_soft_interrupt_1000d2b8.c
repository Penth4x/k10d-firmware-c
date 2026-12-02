/* @k10d dispatch_soft_interrupt_1000d2b8 @ 0x1000d2b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_soft_interrupt_1000d2b8(void)

{
  code *r12_in;
  uint uVar1;
  int caller_r14;
  uintptr_t sp;
  uint32_t *puVar2;
  uint in_ps;
  byte bVar3;
  byte bVar4;
  uint32_t uStack_c;
  uint8_t *puStack_8;
  uint32_t uStack_4;
  
  bVar4 = 0;
  bVar3 = 0;
  uStack_c = *(uint32_t *)(caller_r14 + 0x50);
  uStack_4 = _DAT_6a003774;
  puStack_8 = &DAT_6a003774;
  puVar2 = &uStack_c;
  _DAT_6a003774 = caller_r14;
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
