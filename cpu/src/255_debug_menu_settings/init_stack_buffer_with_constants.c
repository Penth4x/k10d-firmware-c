/* @k10d init_stack_buffer_with_constants @ 0x104ef1a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_stack_buffer_with_constants(uint32_t param_x0)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  /* stock frame offsets 0x4a..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    uint16_t auStack_4a[10];
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t auStack_1a[9];
  } frame_;
  frame_.auStack_1a[0] = 0;
  frame_.auStack_1a[1] = 0;
  frame_.auStack_1a[2] = 0;
  frame_.auStack_1a[3] = 0;
  frame_.auStack_1a[4] = 0;
  frame_.auStack_1a[5] = 0;
  frame_.auStack_1a[6] = 0;
  frame_.auStack_1a[7] = 0;
  frame_.auStack_1a[8] = 0;
  frame_.auStack_4a[0] = 0x26;
  frame_.auStack_4a[1] = 0x4b;
  frame_.auStack_4a[2] = 0xf;
  frame_.auStack_4a[3] = 0xea;
  frame_.auStack_4a[4] = 0xd6;
  frame_.auStack_4a[5] = 0x40;
  frame_.auStack_4a[6] = 0x40;
  frame_.auStack_4a[7] = 0xca;
  frame_.auStack_4a[8] = 0xf6;
  frame_.uStack_36 = 0xfe;
  frame_.uStack_34 = 0xf;
  frame_.uStack_32 = 0xfe;
  frame_.uStack_30 = 5;
  frame_.uStack_2e = 0xfe;
  frame_.uStack_2c = 5;
  frame_.uStack_2a = 0xfe;
  frame_.uStack_28 = 5;
  frame_.uStack_26 = 0xfe;
  frame_.uStack_24 = 0xf;
  frame_.uStack_22 = 0xff;
  frame_.uStack_20 = 0;
  frame_.uStack_1e = 0xff;
  frame_.uStack_1c = 0;
  iVar2 = 2;
  iVar1 = 0;
  do {
    *(uint16_t *)((int)frame_.auStack_1a + iVar1) = *(uint16_t *)((int)frame_.auStack_4a + iVar1);
    *(uint16_t *)((int)frame_.auStack_1a + iVar1 + 2) = *(uint16_t *)((int)frame_.auStack_4a + iVar1 + 2);
    iVar2 = iVar2 + -1;
    *(uint16_t *)((int)frame_.auStack_1a + iVar1 + 4) = *(uint16_t *)((int)frame_.auStack_4a + iVar1 + 4);
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  empty_stub_104ef29e(0);
  return;
}
