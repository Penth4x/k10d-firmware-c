/* @k10d build_and_send_event_packet_104c9df2 @ 0x104c9df2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 235_settings_menu (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

int build_and_send_event_packet_104c9df2(int param_1,int param_2,uint32_t *param_3,uint32_t param_4,uint16_t param_5,
                uint32_t param_6,uint32_t param_7)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  uint32_t uVar6;
  int iVar7;
  int iVar8;
  uint32_t *puVar9;
  /* stock frame offsets 0x58..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_58[7];
    uint8_t pad_0_[40];
    uint32_t auStack_14[2];
    uint32_t uStack_c;
  } frame_;
  puVar9 = (uint32_t *)frame_.auStack_58;
  uVar1 = *(uint32_t *)(param_2 + 0x20);
  uVar2 = *(uint32_t *)(param_2 + 0x24);
  uVar3 = *(uint32_t *)(param_2 + 0x28);
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
  gui_size_new((GuiSize *)(void *)frame_.auStack_14, uVar4 & 0xffff, uVar5 & 0xffff);
  iVar8 = *(int *)(param_2 + 0x1c);
  frame_.uStack_c = 0;
  uVar6 = *(uint32_t *)(param_1 + 0x4c);
  *puVar9 = (uintptr_t)(frame_.auStack_14);
  puVar9[1] = iVar8;
  puVar9[2] = param_4;
  *(uint16_t *)((int)puVar9 + 0xe) = param_5;
  puVar9[4] = param_6;
  puVar9[5] = param_7;
  puVar9[6] = (uintptr_t)(&frame_.uStack_c);
  iVar7 = build_and_send_event_packet_104c2d7c(uVar6,uVar1,uVar2,uVar3,(uint32_t *)*puVar9,puVar9[1],puVar9[2],
                       *(uint16_t *)((int)puVar9 + 0xe),puVar9[4],puVar9[5],
                       (uint32_t *)puVar9[6]);
  if (iVar7 != 0) {
    param_3[6] = frame_.uStack_c;
    uVar1 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_14);
    *param_3 = uVar1;
    uVar1 = gui_size_get_height((const GuiSize *)(const void *)frame_.auStack_14);
    param_3[1] = uVar1;
    param_3[0xb] = param_4;
    param_3[4] = (uint)*(ushort *)(param_1 + 0x1da);
    param_3[5] = (uint)*(ushort *)(param_1 + 0x1de);
    param_3[2] = (uint)*(ushort *)(param_1 + 0x1d8);
    param_3[3] = (uint)*(ushort *)(param_1 + 0x1dc);
    param_3[7] = 1;
    if (iVar8 == 2) {
      param_3[8] = 2;
    }
    else if (iVar8 == 1) {
      param_3[8] = 1;
    }
    else {
      param_3[8] = 0xffffffff;
    }
    param_3[10] = 1;
    *(uint16_t *)(param_3 + 9) = 8;
  }
  gui_size_delete((GuiSize *)(void *)frame_.auStack_14, 2);
  return iVar7;
}
