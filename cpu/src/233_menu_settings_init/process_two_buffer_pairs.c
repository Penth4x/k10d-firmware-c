/* @k10d process_two_buffer_pairs @ 0x104c7e6c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 233_menu_settings_init (unit names are model-proposed)
 * purpose:
 *   Validates and processes two data buffer pairs, extracting fields and calling handlers
 *   based on status codes.
 * summary:
 *   The function initializes a local object and buffer, then calls
 *   compute_buffer_size_and_init to process the first pair (param_4). If successful, it
 *   sets a flag at param_1+0x219. If the first call fails, it extracts fields from param_4
 *   and param_5, calls register_two_pointers_with_flags and forward_event_with_payload with
 *   computed values, and processes the second pair (param_5) via
 *   compute_buffer_size_and_init. It cleans up local resources before returning the result
 *   of the final handler call or 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

uint32_t
process_two_buffer_pairs(int param_1,uint32_t *param_2,void *param_3,int param_4,int param_5,int param_6)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint32_t uVar4;
  void **ppuVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint32_t uVar10;
  uint32_t *puVar11;
  uint16_t *puVar12_h;
  uint32_t auStack_2c0[1];
  uint32_t auStack_26c [2];
  struct {   /* stock frame layout: SP-0x264 .. SP-0x48 (0x21c bytes) */
    cls_105b9458 cStack_264;  /* +0x00 */
    uint32_t auStack_50[2];  /* +0x214 */
  
  uint8_t tail_[16];
} _cfg_264;
  struct {   /* stock frame layout: the callee reads past auStack_48 */
    uint32_t auStack_48[4];
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint8_t pad_2e[2];
    uint32_t auStack_2c[4];
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
  
  uint8_t tail_[10];
} _cfg_48;
  
  
  puVar12_h = (uint16_t *)auStack_2c0;
  *(uint8_t *)(param_1 + 0x219) = 0;
  cls_105b9458_new(&_cfg_264.cStack_264);
  gui_size_new((GuiSize *)(void *)_cfg_264.auStack_50, 0x3c0, 0x280);
  iVar3 = compute_buffer_size_and_init(&_cfg_264.cStack_264,_cfg_264.auStack_50,2);
  if (iVar3 == 0) {
    if (_cfg_264.cStack_264.field_0x10 == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
  }
  else {
    _cfg_48.uStack_38 = 0;
    _cfg_48.uStack_36 = 0;
    _cfg_48.uStack_34 = 0;
    _cfg_48.uStack_32 = 0;
    _cfg_48.uStack_30 = 0;
    _cfg_48.auStack_48[1] = *(uint32_t *)(param_4 + 0x20);
    _cfg_48.auStack_48[2] = *(uint32_t *)(param_4 + 0x24);
    _cfg_48.auStack_48[3] = *(uint32_t *)(param_4 + 0x28);
    _cfg_48.auStack_48[0] = *(uint32_t *)(param_4 + 0x1c);
    puVar11 = (uint32_t *)(param_4 + 0x2c);
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_48.uStack_34 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_48.uStack_38 = (short)uVar4;
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
    _cfg_48.uStack_32 = 0;
    _cfg_48.uStack_30 = 0;
    _cfg_48.uStack_1c = 0;
    _cfg_48.uStack_1a = 0;
    _cfg_48.uStack_18 = 0;
    _cfg_48.uStack_16 = 0;
    _cfg_48.uStack_14 = 0;
    _cfg_48.auStack_2c[1] = _cfg_264.cStack_264.field_0x20;
    _cfg_48.auStack_2c[2] = _cfg_264.cStack_264.field_0x24;
    _cfg_48.auStack_2c[3] = _cfg_264.cStack_264.field_0x28;
    _cfg_48.auStack_2c[0] = _cfg_264.cStack_264.field_0x1c;
    ppuVar5 = (void **)&_cfg_264.cStack_264.field_0x2c;
    _cfg_48.uStack_36 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)ppuVar5);
    _cfg_48.uStack_18 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)ppuVar5);
    _cfg_48.uStack_1c = (short)uVar4;
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)ppuVar5);
    _cfg_48.uStack_16 = 0;
    _cfg_48.uStack_14 = 0;
    _cfg_48.uStack_1a = (short)uVar4;
    iVar3 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_48.auStack_48[0],&_cfg_48.auStack_2c[0]);
    if (iVar3 != 0) {
      playback_viewport_get_view_dim((void *)(uintptr_t)(auStack_26c),(PlaybackViewport *)(uintptr_t)(param_3));
      uVar6 = gui_size_get_width((const GuiSize *)(const void *)auStack_26c);
      gui_size_delete((GuiSize *)(void *)auStack_26c, 2);
      playback_viewport_get_view_dim((void *)(uintptr_t)(auStack_26c),(PlaybackViewport *)(uintptr_t)(param_3));
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)auStack_26c);
      gui_size_delete((GuiSize *)(void *)auStack_26c, 2);
      iVar3 = gui_size_get_width((const GuiSize *)(const void *)param_2);
      iVar8 = gui_size_get_height((const GuiSize *)(const void *)param_2);
      iVar9 = compute_buffer_size_and_init((void *)param_5,param_2,2);
      if (iVar9 != 0) {
        _cfg_48.auStack_2c[1] = *(uint32_t *)(param_5 + 0x20);
        _cfg_48.auStack_2c[2] = *(uint32_t *)(param_5 + 0x24);
        _cfg_48.auStack_2c[3] = *(uint32_t *)(param_5 + 0x28);
        _cfg_48.auStack_2c[0] = *(uint32_t *)(param_5 + 0x1c);
        puVar11 = (uint32_t *)(param_5 + 0x2c);
        uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
        _cfg_48.uStack_18 = (short)uVar4;
        uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
        _cfg_48.uStack_1c = (short)uVar4;
        uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
        _cfg_48.uStack_16 = 0;
        _cfg_48.uStack_14 = 0;
        uVar10 = *(uint32_t *)(param_1 + 0x4c);
        iVar9 = param_6 * 3;
        bVar2 = DAT_105b94e1[iVar9];
        bVar1 = DAT_105b94e0[iVar9];
        _cfg_48.uStack_1a = (short)uVar4;
        puVar12_h[1] = (ushort)(byte)DAT_105b94e2[iVar9];
        forward_event_with_payload(uVar10,&_cfg_48.auStack_2c[0],(ushort)bVar1,(ushort)bVar2,puVar12_h[1]);
        _cfg_48.auStack_48[1] = _cfg_264.cStack_264.field_0x20;
        _cfg_48.auStack_48[2] = _cfg_264.cStack_264.field_0x24;
        _cfg_48.auStack_48[3] = _cfg_264.cStack_264.field_0x28;
        _cfg_48.auStack_48[0] = _cfg_264.cStack_264.field_0x1c;
        uVar4 = gui_size_get_width((const GuiSize *)(const void *)ppuVar5);
        _cfg_48.uStack_34 = (short)uVar4;
        uVar4 = gui_size_get_width((const GuiSize *)(const void *)ppuVar5);
        _cfg_48.uStack_38 = (short)uVar4;
        uVar4 = gui_size_get_height((const GuiSize *)(const void *)ppuVar5);
        _cfg_48.uStack_32 = 0;
        _cfg_48.uStack_30 = 0;
        _cfg_48.auStack_2c[1] = *(uint32_t *)(param_5 + 0x20);
        _cfg_48.auStack_2c[2] = *(uint32_t *)(param_5 + 0x24);
        _cfg_48.auStack_2c[3] = *(uint32_t *)(param_5 + 0x28);
        _cfg_48.auStack_2c[0] = *(uint32_t *)(param_5 + 0x1c);
        _cfg_48.uStack_36 = (short)uVar4;
        uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
        _cfg_48.uStack_1c = (uint16_t)uVar6;
        _cfg_48.uStack_1a = (uint16_t)uVar7;
        _cfg_48.uStack_16 = (uint16_t)(iVar3 - (uVar6 & 0xffff) >> 1);
        _cfg_48.uStack_14 = (uint16_t)(iVar8 - (uVar7 & 0xffff) >> 1);
        _cfg_48.uStack_18 = (short)uVar4;
        uVar4 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_48.auStack_48[0],&_cfg_48.auStack_2c[0]);
        gui_size_delete((GuiSize *)(void *)_cfg_264.auStack_50, 2);
        cls_105b9458_delete(&_cfg_264.cStack_264,2);
        return uVar4;
      }
      if (*(int *)(param_5 + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
  }
  gui_size_delete((GuiSize *)(void *)_cfg_264.auStack_50, 2);
  cls_105b9458_delete(&_cfg_264.cStack_264,2);
  return 0;
}
