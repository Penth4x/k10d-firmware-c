/* @k10d FUN_000e8afe @ 0x000e8afe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t FUN_000e8afe(void)

{
  uint32_t uVar1;
  uintptr_t sp;
  /* stock frame offsets 0x1a..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    ushort uStack_1a;
    short sStack_18;
    ushort uStack_16;
  } frame_;
  uVar1 = 1;
  frame_.uStack_1a = 0;
  frame_.sStack_18 = 0;
  frame_.uStack_16 = 0;
  do {
    frame_.sStack_18 = frame_.sStack_18 + frame_.uStack_16;
    poll_until_transfer_complete(1,&frame_.uStack_1a,&frame_.sStack_18,0xd7);
    frame_.uStack_16 = 0;
    poll_until_transfer_complete(0,&frame_.uStack_1a,&frame_.uStack_16,0xd7);
    if (0xd7 < frame_.uStack_1a) break;
  } while (frame_.uStack_16 < 0x23);
  if (((0x54 < frame_.uStack_1a) && (frame_.uStack_1a < 0xd8)) && (frame_.uStack_16 < 0x42)) {
    if (frame_.uStack_1a < 0x96) {
      DAT_0003c040 = DAT_0003c040 << 1 | 0x40;
    }
    else {
      DAT_0003c040 = DAT_0003c040 << 1 | 0x41;
    }
    uVar1 = 0;
  }
  return uVar1;
}
