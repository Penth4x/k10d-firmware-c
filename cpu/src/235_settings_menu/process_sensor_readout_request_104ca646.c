/* @k10d process_sensor_readout_request_104ca646 @ 0x104ca646
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 235_settings_menu (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"

int process_sensor_readout_request_104ca646(int param_1,void *param_2,int param_3,int param_4,int param_5)

{
  byte bVar1;
  byte bVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  uint32_t *puVar11;
  int iVar12;
  uint16_t *puVar13_h;
  uint32_t auStack_a8[1];
  struct {   /* stock frame layout: SP-0x58 .. SP-0x2e (0x2a bytes) */
    uint32_t uStack_58;  /* +0x00 */
    uint32_t auStack_54[7];  /* +0x04 */
    uint16_t uStack_38;  /* +0x20 */
    uint16_t uStack_36;  /* +0x22 */
    uint16_t uStack_34;  /* +0x24 */
    uint16_t uStack_32;  /* +0x26 */
    uint16_t uStack_30;  /* +0x28 */
  
  uint8_t tail_[16];
} _cfg_58;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes; includes auStack_14 + local_10) */
    uint32_t auStack_2c[4];
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t auStack_14[2];
    uint8_t local_10[8];
  } _cfg_2c;
  
  
  puVar13_h = (uint16_t *)auStack_a8;
  copy_large_struct((uint32_t *)(param_4 + 0x34),(uint32_t *)(param_3 + 0x34));
  *(uint32_t *)(param_4 + 0x18) = *(uint32_t *)(param_3 + 0x18);
  *(uint8_t *)(param_1 + 0x219) = 0;
  playback_viewport_get_origin((void *)(uintptr_t)(_cfg_2c.local_10),(PlaybackViewport *)(uintptr_t)(param_2));
  iVar7 = 8;
  do {
    iVar12 = iVar7 + -4;
    *(uint32_t *)((int)_cfg_58.auStack_54 + iVar7) = *(uint32_t *)((int)_cfg_2c.auStack_14 + iVar7);
    iVar7 = iVar12;
  } while (iVar12 != 0);
  _cfg_58.auStack_54[3] = 1;
  _cfg_58.auStack_54[4] = 0;
  _cfg_58.auStack_54[5] = 0;
  _cfg_58.auStack_54[6] = 0;
  _cfg_58.uStack_38 = 0;
  _cfg_58.uStack_36 = 0;
  _cfg_58.uStack_34 = 0;
  _cfg_58.uStack_32 = 0;
  _cfg_58.uStack_30 = 0;
  _cfg_2c.auStack_2c[0] = 1;
  _cfg_2c.auStack_2c[1] = 0;
  _cfg_2c.auStack_2c[2] = 0;
  _cfg_2c.auStack_2c[3] = 0;
  _cfg_2c.uStack_1c = 0;
  _cfg_2c.uStack_1a = 0;
  _cfg_2c.uStack_18 = 0;
  _cfg_2c.uStack_16 = 0;
  _cfg_2c.auStack_14[0] = 0;
  playback_viewport_get_view_dim((void *)(uintptr_t)(&_cfg_58.uStack_58),(PlaybackViewport *)(uintptr_t)(param_2));
  uVar5 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_58.uStack_58);
  gui_size_delete((GuiSize *)(void *)&_cfg_58.uStack_58, 2);
  playback_viewport_get_view_dim((void *)(uintptr_t)(&_cfg_58.uStack_58),(PlaybackViewport *)(uintptr_t)(param_2));
  uVar6 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_58.uStack_58);
  gui_size_delete((GuiSize *)(void *)&_cfg_58.uStack_58, 2);
  puVar4 = _cfg_58.auStack_54 + 1;
  iVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar4);
  iVar12 = gui_size_get_height((const GuiSize *)(const void *)puVar4);
  iVar8 = compute_buffer_size_and_init((void *)param_4,puVar4,2);
  if (iVar8 == 0) {
    if (*(int *)(param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)(param_4 + 0x210) = 0;
    gui_size_delete((GuiSize *)(void *)puVar4, 2);
    iVar7 = 0;
  }
  else {
    _cfg_2c.auStack_2c[1] = *(uint32_t *)(param_4 + 0x20);
    _cfg_2c.auStack_2c[2] = *(uint32_t *)(param_4 + 0x24);
    _cfg_2c.auStack_2c[3] = *(uint32_t *)(param_4 + 0x28);
    _cfg_2c.auStack_2c[0] = *(uint32_t *)(param_4 + 0x1c);
    puVar3 = (uint32_t *)(param_4 + 0x2c);
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_2c.uStack_18 = (short)uVar9;
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_2c.uStack_1c = (short)uVar9;
    uVar9 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
    iVar8 = param_5 * 3;
    _cfg_2c.uStack_16 = 0;
    _cfg_2c.auStack_14[0] = 0;
    uVar10 = *(uint32_t *)(param_1 + 0x4c);
    bVar2 = DAT_105b94e1[iVar8];
    bVar1 = DAT_105b94e0[iVar8];
    _cfg_2c.uStack_1a = (short)uVar9;
    puVar13_h[1] = (ushort)(byte)DAT_105b94e2[iVar8];
    forward_event_with_payload(uVar10,&_cfg_2c.auStack_2c[0],(ushort)bVar1,(ushort)bVar2,puVar13_h[1]);
    _cfg_58.auStack_54[4] = *(uint32_t *)(param_3 + 0x20);
    _cfg_58.auStack_54[5] = *(uint32_t *)(param_3 + 0x24);
    _cfg_58.auStack_54[6] = *(uint32_t *)(param_3 + 0x28);
    _cfg_58.auStack_54[3] = *(uint32_t *)(param_3 + 0x1c);
    puVar11 = (uint32_t *)(param_3 + 0x2c);
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_58.uStack_34 = (short)uVar9;
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_58.uStack_38 = (short)uVar9;
    uVar9 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
    _cfg_58.uStack_32 = 0;
    _cfg_58.uStack_30 = 0;
    _cfg_2c.auStack_2c[1] = *(uint32_t *)(param_4 + 0x20);
    _cfg_2c.auStack_2c[2] = *(uint32_t *)(param_4 + 0x24);
    _cfg_2c.auStack_2c[3] = *(uint32_t *)(param_4 + 0x28);
    _cfg_2c.auStack_2c[0] = *(uint32_t *)(param_4 + 0x1c);
    _cfg_58.uStack_36 = (short)uVar9;
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_2c.uStack_1c = (uint16_t)uVar5;
    _cfg_2c.uStack_1a = (uint16_t)uVar6;
    _cfg_2c.uStack_16 = (uint16_t)(iVar7 - (uVar5 & 0xffff) >> 1);
    _cfg_2c.auStack_14[0] = (uint16_t)(iVar12 - (uVar6 & 0xffff) >> 1);
    _cfg_2c.uStack_18 = (short)uVar9;
    iVar7 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),_cfg_58.auStack_54 + 3,&_cfg_2c.auStack_2c[0]);
    if (iVar7 == 0) {
      *(uint8_t *)(param_4 + 0x210) = 0;
    }
    else {
      *(uint8_t *)(param_4 + 0x210) = 1;
    }
    gui_size_delete((GuiSize *)(void *)puVar4, 2);
  }
  return iVar7;
}
