/* @k10d process_sensor_readout_request_104c6e54 @ 0x104c6e54
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 233_menu_settings_init (unit names are model-proposed)
 * purpose:
 *   Processes a sensor readout request by validating parameters, preparing a data buffer,
 *   and dispatching the readout command.
 * summary:
 *   The function initializes a local object and extracts 16-bit values from param_4. It
 *   calls compute_buffer_size_and_init to validate or prepare the request; if successful,
 *   it sets a flag at param_1+0x219. If the initial check fails, it constructs a detailed
 *   structure with coordinates and parameters, calls register_two_pointers_with_flags for
 *   further processing, and finally invokes configure_viewport_transform_params to execute
 *   the operation, updating fields in param_3 with derived values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"
#include "sensor_pipe_buf_ops.h"

/* WARNING: Type propagation algorithm not settling */

int process_sensor_readout_request_104c6e54(int param_1,uint32_t *param_2,int param_3,int param_4,uint32_t param_5,
                int param_6)

{
  uint32_t *puVar1;
  uint uVar2;
  uint uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  void **ppuVar10;
  uint32_t *puVar11;
  int iVar12;
  int *piVar13;
  uint32_t auStack_34c[2];
  struct {   /* stock frame layout: SP-0x2ec .. SP-0x92 (0x25a bytes, merged) */
    uint32_t *puStack_2ec;  /* +0x00 */
    uint8_t auStack_2e8[4];  /* +0x04 */
    uint32_t uStack_2e4;  /* +0x08 */
    uint8_t auStack_2e0[8];  /* +0x0c */
    cls_105b9458 cStack_2d8;  /* +0x14 */
    uint32_t auStack_c4[2];  /* +0x228 */
    uint32_t uStack_bc;  /* +0x230 */
    uint32_t auStack_b8[4];  /* +0x234 */
    uint32_t uStack_a8;  /* +0x244 */
    uint32_t uStack_a4;  /* +0x248 */
    uint32_t uStack_a0;  /* +0x24c */
    uint16_t uStack_9c;  /* +0x250 */
    uint16_t uStack_9a;  /* +0x252 */
    uint16_t uStack_98;  /* +0x254 */
    uint16_t uStack_96;  /* +0x256 */
    uint16_t uStack_94;  /* +0x258 */
  
  uint8_t tail_[16];
} _cfg_2ec;
  struct {   /* stock frame layout: the callee reads past auStack_90 */
    uint32_t auStack_90[4];
    uint16_t uStack_80;
    uint16_t uStack_7e;
    uint16_t uStack_7c;
    uint16_t uStack_7a;
    uint16_t uStack_78;
  
  uint8_t tail_[2];
} _cfg_90;
  uint32_t auStack_74[23];  /* playback_viewport_new writes 0x5c (92) bytes */
  struct {   /* stock frame layout: SP-0x1c .. SP-0x8 (0x14 bytes, merged) */
    uint32_t uStack_1c;  /* +0x00 */
    uint8_t auStack_18[4];  /* +0x04 */
    uint32_t uStack_14;  /* +0x08 */
    uint8_t auStack_10[8];  /* +0x0c */
  } _cfg_1c;
  
  piVar13 = (int *)auStack_34c;
  *(uint8_t *)(param_1 + 0x219) = 0;
  _cfg_2ec.puStack_2ec = param_2;
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)(param_4 + 0x2c));
  uVar2 = uVar2 & 0xffff;
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)(param_4 + 0x2c));
  uVar3 = uVar3 & 0xffff;
  cls_105b9458_new(&_cfg_2ec.cStack_2d8);
  gui_size_new((GuiSize *)(void *)_cfg_2ec.auStack_c4, uVar2, uVar3);
  playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_1c.auStack_18),(PlaybackViewport *)(uintptr_t)((void *)param_3));
  iVar6 = 8;
  do {
    iVar12 = iVar6 + -4;
    *(uint32_t *)((int)&_cfg_2ec.puStack_2ec + iVar6) = *(uint32_t *)((int)&_cfg_1c.uStack_1c + iVar6);
    iVar6 = iVar12;
  } while (iVar12 != 0);
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)_cfg_2ec.auStack_2e8);
  playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_1c.auStack_10),(PlaybackViewport *)(uintptr_t)((void *)param_3));
  iVar6 = 8;
  do {
    iVar12 = iVar6 + -4;
    *(uint32_t *)((int)_cfg_2ec.auStack_2e0 + iVar6 + 0xfffffffcU) =
         *(uint32_t *)((int)&_cfg_1c.uStack_14 + iVar6);
    iVar6 = iVar12;
  } while (iVar12 != 0);
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)_cfg_2ec.auStack_2e0);
  gui_size_new((GuiSize *)(void *)&_cfg_2ec.uStack_bc, uVar4, uVar5);
  gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_2e0, 2);
  gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_2e8, 2);
  compute_and_store_two_word_result((int)(_cfg_1c.auStack_10), (uint32_t)(param_1), (uint32_t *)(_cfg_2ec.auStack_c4), (uint32_t *)(&_cfg_2ec.uStack_bc));
  iVar6 = 8;
  do {
    iVar12 = iVar6 + -4;
    *(uint32_t *)((int)_cfg_2ec.auStack_b8 + iVar6) = *(uint32_t *)((int)&_cfg_1c.uStack_14 + iVar6);
    iVar6 = iVar12;
  } while (iVar12 != 0);
  puVar1 = _cfg_2ec.auStack_b8 + 1;
  iVar6 = compute_buffer_size_and_init(&_cfg_2ec.cStack_2d8,puVar1,2);
  if (iVar6 == 0) {
    if (_cfg_2ec.cStack_2d8.field_0x10 == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    gui_size_delete((GuiSize *)(void *)puVar1, 2);
    gui_size_delete((GuiSize *)(void *)&_cfg_2ec.uStack_bc, 2);
    gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_c4, 2);
    cls_105b9458_delete(&_cfg_2ec.cStack_2d8,2);
    iVar6 = 0;
  }
  else {
    _cfg_2ec.uStack_9c = 0;
    _cfg_2ec.uStack_9a = 0;
    _cfg_2ec.uStack_98 = 0;
    _cfg_2ec.uStack_96 = 0;
    _cfg_2ec.uStack_94 = 0;
    _cfg_2ec.uStack_a8 = *(uint32_t *)(param_4 + 0x20);
    _cfg_2ec.uStack_a4 = *(uint32_t *)(param_4 + 0x24);
    _cfg_2ec.uStack_a0 = *(uint32_t *)(param_4 + 0x28);
    _cfg_2ec.auStack_b8[3] = *(uint32_t *)(param_4 + 0x1c);
    puVar11 = (uint32_t *)(param_4 + 0x2c);
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_2ec.uStack_98 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_2ec.uStack_9c = (short)uVar4;
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
    _cfg_2ec.uStack_9a = (short)uVar4;
    _cfg_2ec.uStack_96 = 0;
    _cfg_2ec.uStack_94 = 0;
    _cfg_90.auStack_90[0] = 1;
    _cfg_90.auStack_90[1] = 0;
    _cfg_90.auStack_90[2] = 0;
    _cfg_90.auStack_90[3] = 0;
    _cfg_90.uStack_80 = 0;
    _cfg_90.uStack_7e = 0;
    _cfg_90.uStack_7c = 0;
    _cfg_90.uStack_7a = 0;
    _cfg_90.uStack_78 = 0;
    _cfg_90.auStack_90[1] = _cfg_2ec.cStack_2d8.field_0x20;
    _cfg_90.auStack_90[2] = _cfg_2ec.cStack_2d8.field_0x24;
    _cfg_90.auStack_90[3] = _cfg_2ec.cStack_2d8.field_0x28;
    ppuVar10 = (void **)&_cfg_2ec.cStack_2d8.field_0x2c;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)ppuVar10);
    _cfg_90.uStack_7c = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)ppuVar10);
    _cfg_90.uStack_80 = (short)uVar4;
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)ppuVar10);
    _cfg_90.uStack_7a = 0;
    _cfg_90.uStack_78 = 0;
    _cfg_90.uStack_7e = (short)uVar4;
    iVar6 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),_cfg_2ec.auStack_b8 + 3,&_cfg_90.auStack_90[0]);
    if (iVar6 == 0) {
      gui_size_delete((GuiSize *)(void *)puVar1, 2);
      gui_size_delete((GuiSize *)(void *)&_cfg_2ec.uStack_bc, 2);
      gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_c4, 2);
      cls_105b9458_delete(&_cfg_2ec.cStack_2d8,2);
      iVar6 = 0;
    }
    else {
      playback_viewport_new((PlaybackViewport *)(uintptr_t)(auStack_74));
      playback_viewport_get_src_dim((void *)(uintptr_t)((int)(_cfg_2ec.auStack_2e0)), (PlaybackViewport *)(uintptr_t)((int)(param_3)));
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)_cfg_2ec.auStack_2e0);
      playback_viewport_get_src_dim((void *)(uintptr_t)((int)(_cfg_2ec.auStack_2e8)), (PlaybackViewport *)(uintptr_t)((int)(param_3)));
      uVar8 = gui_size_get_height((const GuiSize *)(const void *)_cfg_2ec.auStack_2e8);
      uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
      uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
      *(short *)((int)piVar13 + 2) = (short)uVar4;
      *(uint16_t *)((int)piVar13 + 6) = 100;
      playback_viewport_init((PlaybackViewport *)(uintptr_t)(auStack_74),uVar7 & 0xffff,uVar8 & 0xffff,uVar9 & 0xffff,
                   *(uint16_t *)((int)piVar13 + 2),*(uint16_t *)((int)piVar13 + 6));
      gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_2e8, 2);
      gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_2e0, 2);
      playback_viewport_set_rotation((PlaybackViewport *)(uintptr_t)(auStack_74),*(uint32_t *)(param_3 + 0x2c));
      *piVar13 = param_5;
      piVar13[1] = param_6;
      iVar6 = configure_viewport_transform_params(param_1,_cfg_2ec.puStack_2ec,(int)auStack_74,(uint8_t *)&_cfg_2ec.cStack_2d8,*piVar13,
                           piVar13[1]);
      *(int *)(param_3 + 0x38) = (int)uVar2 >> 1;
      *(int *)(param_3 + 0x3c) = (int)uVar3 >> 1;
      *(uint32_t *)(param_3 + 0x40) = 0;
      *(uint32_t *)(param_3 + 0x44) = 0;
      *(uint *)(param_3 + 0x48) = uVar2 - 1;
      *(uint *)(param_3 + 0x4c) = uVar3 - 1;
      playback_viewport_delete((PlaybackViewport *)(uintptr_t)(auStack_74),2);
      gui_size_delete((GuiSize *)(void *)puVar1, 2);
      gui_size_delete((GuiSize *)(void *)&_cfg_2ec.uStack_bc, 2);
      gui_size_delete((GuiSize *)(void *)_cfg_2ec.auStack_c4, 2);
      cls_105b9458_delete(&_cfg_2ec.cStack_2d8,2);
    }
  }
  return iVar6;
}
