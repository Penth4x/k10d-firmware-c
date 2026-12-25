/*
 * ViewportCropOps (6 viewport/crop/zoom helpers from 233_, VA 0x104c6160..0x104c8616)
 * Consolidated from 233_menu_settings_init (6 functions).
 * VA range: 0x104c6160..0x104c8616.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "viewport_crop_ops.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "config_mgr_ops.h"
#include "sensor_pipe_cmd_ops.h"
#include "sensor_pipe_buf_ops.h"
#include "runtime_lib_ops.h"

/* @k10d configure_viewport_transform_params @ 0x104c6160
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 233_menu_settings_init (unit names are model-proposed)
 * purpose:
 *   Computes center offsets and scaling factors from input coordinates, then configures a
 *   transform structure via helper calls.
 * summary:
 *   The function initializes a local structure with default values and computes center
 *   offsets (uStack_302, uStack_306) by averaging differences between input coordinates
 *   (param_2) and reference values. It checks status flags in param_4 and param_5 to
 *   determine if a special scaling or transformation path is needed, calling helpers like
 *   compute_six_fixed_point_values and clamp_crop_to_sensor_bounds to apply the calculated
 *   parameters. It sets a flag at param_1 + 0x219 to indicate success or a specific state
 *   based on the results of these helper calls.
 * @end */

/* WARNING: Instruction at (ram,0x104c64c2) overlaps instruction at (ram,0x104c64c0)
    */
/* WARNING: Type propagation algorithm not settling */

__attribute__((noinline, noipa)) int configure_viewport_transform_params(int param_1,uint32_t *param_2,int param_3,uint8_t *param_4,int param_5,
                int param_6)

{
  viewport_crop_ctx *ctx = (viewport_crop_ctx *)(uintptr_t)param_1;
  struct {
    uint32_t uStack_2d8;
    uint32_t uStack_2d4;
    uint32_t uStack_2d0;
    uint32_t uStack_2cc;
    uint16_t uStack_2c8;
    uint16_t uStack_2c6;
    uint16_t uStack_2c4;
    uint16_t uStack_2c2;
    uint16_t uStack_2c0;
    uint8_t _pad_1a[2];  /* +0x1a */
    uint8_t auStack_2bc[532];  /* +0x1c */
    uint8_t auStack_a8[8];  /* +0x230 */
    uint32_t auStack_a0[2];  /* +0x238 */
    uint32_t auStack_98[23];  /* +0x240 */
    uint32_t auStack_3c[2];  /* +0x29c */
    uint8_t auStack_34[4];  /* +0x2a4 */
    uint32_t uStack_30;  /* +0x2a8 */
    uint8_t auStack_2c[8];  /* +0x2ac */
    int auStack_24[2];  /* +0x2b4 */
    uint32_t auStack_1c[4];  /* +0x2bc */
    uint16_t auStack_c[2];  /* +0x2cc */
  } _cfg_2d8;
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  uint16_t uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint32_t uVar13;
  char cVar15;
  uint *puVar14;
  uint8_t *puVar16;
  uint uVar17;
  uint32_t *puVar18;
  uint32_t *puVar19;
  int iVar20;
  int *piVar21;
  uint32_t auStack_3b4[10];
  uint uStack_368;
  uint8_t *puStack_35c;
  uint uStack_310;
  uint uStack_30c;
  uint16_t uStack_306;
  uint16_t uStack_302;
  struct {   /* stock frame layout: SP-0x300 .. SP-0x2da (aiStack_300+3 is 0x1a-byte desc) */
    int aiStack_300[7];
    uint16_t uStack_2e4;
    uint16_t uStack_2e2;
    uint16_t uStack_2e0;
    uint16_t uStack_2de;
    uint16_t uStack_2dc;
  } _cfg_300;
  
  piVar21 = (int *)auStack_3b4;
  ctx->status_flag_0x219 = 0;
  piVar5 = _cfg_300.aiStack_300 + 3;
  _cfg_300.aiStack_300[0] = -0xf4;
  _cfg_300.aiStack_300[3] = 1;
  _cfg_300.aiStack_300[4] = 0;
  _cfg_300.aiStack_300[5] = 0;
  _cfg_300.aiStack_300[6] = 0;
  _cfg_300.uStack_2e4 = 0;
  _cfg_300.uStack_2e2 = 0;
  _cfg_300.uStack_2e0 = 0;
  _cfg_300.uStack_2de = 0;
  _cfg_300.uStack_2dc = 0;
  _cfg_2d8.uStack_2d8 = 1;
  _cfg_2d8.uStack_2d4 = 0;
  _cfg_2d8.uStack_2d0 = 0;
  _cfg_2d8.uStack_2cc = 0;
  _cfg_2d8.uStack_2c8 = 0;
  _cfg_2d8.uStack_2c6 = _cfg_2d8.uStack_2c8;
  _cfg_2d8.uStack_2c4 = _cfg_2d8.uStack_2c8;
  _cfg_2d8.uStack_2c2 = _cfg_2d8.uStack_2c8;
  _cfg_2d8.uStack_2c0 = _cfg_2d8.uStack_2c8;
  playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_2d8.auStack_a8),(PlaybackViewport *)(uintptr_t)((void *)param_3));
  iVar10 = 8;
  do {
    iVar20 = iVar10 + -4;
    *(uint32_t *)((int)_cfg_300.aiStack_300 + iVar10) = *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0x210);
    iVar10 = iVar20;
  } while (iVar20 != 0);
  piVar6 = _cfg_300.aiStack_300 + 1;
  uStack_30c = gui_size_get_width((const GuiSize *)(const void *)piVar6);
  uStack_30c = uStack_30c & 0xffff;
  gui_size_delete((GuiSize *)(void *)piVar6, 2);
  playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_2d8.auStack_a8),(PlaybackViewport *)(uintptr_t)((void *)param_3));
  iVar10 = 8;
  do {
    iVar20 = iVar10 + -4;
    *(uint32_t *)((int)_cfg_300.aiStack_300 + iVar10) = *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0x210);
    iVar10 = iVar20;
  } while (iVar20 != 0);
  uStack_310 = gui_size_get_height((const GuiSize *)(const void *)piVar6);
  uStack_310 = uStack_310 & 0xffff;
  gui_size_delete((GuiSize *)(void *)piVar6, 2);
  iVar10 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  uStack_302 = (uint16_t)(iVar10 - uStack_30c >> 1);
  iVar10 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  uStack_306 = (uint16_t)(iVar10 - uStack_310 >> 1);
  _cfg_2d8.auStack_c[0] = *(uint16_t *)(param_3 + 0x50);
  _cfg_2d8.auStack_c[1] = *(uint16_t *)(param_3 + 0x52);
  _cfg_2d8.auStack_24[0] = *(int *)(param_3 + 0x38);
  _cfg_2d8.auStack_24[1] = *(int *)(param_3 + 0x3c);
  cls_105b9458_new((cls_105b9458 *)_cfg_2d8.auStack_2bc);
  puStack_35c = param_4;
  if (*(int *)(param_4 + 0x18) == 1) {
    puVar16 = param_4 + 0x34;
    iVar10 = read_struct_field_at_index_104c2890(puVar16,0x28);
    if (((iVar10 == 1) && (iVar10 = read_struct_field_at_index_104c2890(puVar16,0x29), iVar10 == 1)) &&
       (*(short *)(param_3 + 0x32) == 100)) {
      iVar10 = cm_FUN_104c284c((int)(puVar16), (int)(1));
      uVar9 = *(uint *)(iVar10 + 8) & 0xfffe;
      uVar17 = *(uint *)(iVar10 + 0x10) & 0xfffe;
      uVar8 = *(uint *)(iVar10 + 0xc) & 0xfffe;
      uVar4 = *(uint *)(iVar10 + 0x14) & 0xfffe;
      puVar18 = (uint32_t *)(param_4 + 0x2c);
      uVar11 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
      uVar12 = gui_size_get_height((const GuiSize *)(const void *)puVar18);
      if ((((uVar17 + uVar9 * 2 & 0xffff) == (uVar11 & 0xffff)) &&
          ((uVar4 + uVar8 * 2 & 0xffff) == (uVar12 & 0xffff))) && ((uVar9 == 0 && (uVar8 != 0)))) {
        gui_size_new((GuiSize *)(void *)_cfg_2d8.auStack_a0, uVar17, uVar4);
        iVar10 = compute_buffer_size_and_init((cls_105b9458 *)_cfg_2d8.auStack_2bc,_cfg_2d8.auStack_a0,2);
        if (iVar10 == 0) {
          if (*(uint32_t *)((char *)_cfg_2d8.auStack_2bc + 0x10) == 2) {
            ctx->status_flag_0x219 = 1;
          }
        }
        else {
          _cfg_300.aiStack_300[4] = *(int *)(param_4 + 0x20);
          _cfg_300.aiStack_300[5] = *(int *)(param_4 + 0x24);
          _cfg_300.aiStack_300[6] = *(int *)(param_4 + 0x28);
          _cfg_300.aiStack_300[3] = *(int *)(param_4 + 0x1c);
          uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
          _cfg_300.uStack_2e4 = (uint16_t)uVar17;
          _cfg_300.uStack_2e2 = (uint16_t)uVar4;
          _cfg_300.uStack_2de = 0;
          _cfg_300.uStack_2dc = (uint16_t)uVar8;
          _cfg_2d8.uStack_2d4 = *(uint32_t *)((char *)_cfg_2d8.auStack_2bc + 0x20);
          _cfg_2d8.uStack_2d0 = *(uint32_t *)((char *)_cfg_2d8.auStack_2bc + 0x24);
          _cfg_2d8.uStack_2cc = *(uint32_t *)((char *)_cfg_2d8.auStack_2bc + 0x28);
          _cfg_2d8.uStack_2d8 = *(uint32_t *)((char *)_cfg_2d8.auStack_2bc + 0x1c);
          puVar18 = (uint32_t *)(_cfg_2d8.auStack_2bc + 0x2c);
          _cfg_300.uStack_2e0 = (short)uVar13;
          uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
          _cfg_2d8.uStack_2c4 = (short)uVar13;
          uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
          _cfg_2d8.uStack_2c8 = (short)uVar13;
          uVar13 = gui_size_get_height((const GuiSize *)(const void *)puVar18);
          _cfg_2d8.uStack_2c2 = 0;
          _cfg_2d8.uStack_2c0 = 0;
          _cfg_2d8.uStack_2c6 = (short)uVar13;
          iVar10 = register_two_pointers_with_flags(ctx->field_0x4c,piVar5,&_cfg_2d8.uStack_2d8);
          if (iVar10 != 0) {
            playback_viewport_new((PlaybackViewport *)(uintptr_t)(_cfg_2d8.auStack_98));
            cVar15 = cm_read_byte_at_offset_104c2842(param_4 + 0x34,2);
            if (cVar15 == '\0') {
              uStack_368 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
              uVar13 = gui_size_get_height((const GuiSize *)(const void *)puVar18);
              uVar7 = (uint16_t)uVar13;
            }
            else {
              puVar14 = (uint *)cm_FUN_104c284c((int)(param_4 + 0x34), (int)(2));
              uStack_368 = *puVar14;
              uVar7 = (uint16_t)puVar14[1];
            }
            uStack_368 = uStack_368 & 0xffff;
            playback_viewport_get_src_dim((void *)(uintptr_t)((int)(&_cfg_2d8.auStack_3c[0])), (PlaybackViewport *)(uintptr_t)((int)(param_3)));
            uVar4 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(&_cfg_2d8.auStack_3c[0]));
            playback_viewport_get_src_dim((void *)(uintptr_t)((int)(_cfg_2d8.auStack_2c)), (PlaybackViewport *)(uintptr_t)((int)(param_3)));
            iVar10 = 8;
            do {
              iVar20 = iVar10 + -4;
              *(uint32_t *)((int)&_cfg_2d8.auStack_3c[1] + iVar10) = *(uint32_t *)(_cfg_2d8.auStack_2c + iVar10 + -4);
              iVar10 = iVar20;
            } while (iVar20 != 0);
            uVar8 = gui_size_get_height((const GuiSize *)(const void *)_cfg_2d8.auStack_34);
            *(uint16_t *)((int)piVar21 + 2) = uVar7;
            *(uint16_t *)((int)piVar21 + 6) = 100;
            playback_viewport_init((PlaybackViewport *)(uintptr_t)(_cfg_2d8.auStack_98),uVar4 & 0xffff,uVar8 & 0xffff,uStack_368,
                         *(uint16_t *)((int)piVar21 + 2),*(uint16_t *)((int)piVar21 + 6));
            gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_34, 2);
            gui_size_delete((GuiSize *)(void *)(uintptr_t)(&_cfg_2d8.auStack_3c[0]), 2);
            if (ctx->field_0x6c == '\0') {
              uVar13 = 5;
            }
            else {
              uVar13 = read_struct_field_at_index_104c2890(param_4 + 0x34,0);
            }
            playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(_cfg_2d8.auStack_98),uVar13);
            playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_2d8.auStack_34),(PlaybackViewport *)(uintptr_t)(_cfg_2d8.auStack_98));
            uStack_30c = gui_size_get_width((const GuiSize *)(const void *)_cfg_2d8.auStack_34);
            uStack_30c = uStack_30c & 0xffff;
            gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_34, 2);
            playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_2d8.auStack_34),(PlaybackViewport *)(uintptr_t)(_cfg_2d8.auStack_98));
            uStack_310 = gui_size_get_height((const GuiSize *)(const void *)_cfg_2d8.auStack_34);
            uStack_310 = uStack_310 & 0xffff;
            gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_34, 2);
            iVar10 = gui_size_get_width((const GuiSize *)(const void *)param_2);
            uStack_302 = (uint16_t)(iVar10 - uStack_30c >> 1);
            iVar10 = gui_size_get_height((const GuiSize *)(const void *)param_2);
            uStack_306 = (uint16_t)(iVar10 - uStack_310 >> 1);
            uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
            _cfg_2d8.auStack_c[0] = (uint16_t)(((uVar4 & 0xffff) << 8) / uStack_30c);
            uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar18);
            _cfg_2d8.auStack_c[1] = (uint16_t)(((uVar4 & 0xffff) << 8) / uStack_310);
            uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
            _cfg_2d8.auStack_24[0] = (int)(uVar4 & 0xffff) >> 1;
            uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar18);
            _cfg_2d8.auStack_24[1] = (int)(uVar4 & 0xffff) >> 1;
            puStack_35c = _cfg_2d8.auStack_2bc;
            playback_viewport_delete((PlaybackViewport *)(uintptr_t)(_cfg_2d8.auStack_98),2);
            gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_a0, 2);
            goto code_r0x104c6a34;
          }
        }
        gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_a0, 2);
        goto code_r0x104c6de0;
      }
    }
  }
code_r0x104c6a34:
  iVar20 = compute_buffer_size_and_init((void *)param_5,param_2,2);
  iVar10 = _cfg_300.aiStack_300[0];
  if (iVar20 == 0) {
    if (*(int *)(param_5 + 0x10) == 2) {
      ctx->status_flag_0x219 = 1;
    }
  }
  else {
    *(uint32_t *)(_cfg_2d8.auStack_2bc + _cfg_300.aiStack_300[0] + 0xdc) = *(uint32_t *)(param_5 + 0x20);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + _cfg_300.aiStack_300[0] + 0xe0) = *(uint32_t *)(param_5 + 0x24);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + _cfg_300.aiStack_300[0] + 0xe4) = *(uint32_t *)(param_5 + 0x28);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + _cfg_300.aiStack_300[0] + 0xd8) = *(uint32_t *)(param_5 + 0x1c);
    puVar18 = (uint32_t *)(param_5 + 0x2c);
    uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xec) = (short)uVar13;
    uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xe8) = (short)uVar13;
    uVar13 = gui_size_get_height((const GuiSize *)(const void *)puVar18);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xea) = (short)uVar13;
    *(uint16_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xee) = 0;
    *(uint16_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xf0) = 0;
    iVar20 = param_6 * 3;
    uVar13 = ctx->field_0x4c;
    bVar2 = DAT_105b94e1[iVar20];
    bVar1 = DAT_105b94e0[iVar20];
    *(ushort *)((int)piVar21 + 2) = (ushort)(byte)DAT_105b94e2[iVar20];
    forward_event_with_payload(uVar13,&_cfg_2d8.uStack_2d8,(ushort)bVar1,(ushort)bVar2,*(uint16_t *)((int)piVar21 + 2));
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xc0) = *(uint32_t *)(puStack_35c + 0x20);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xc4) = *(uint32_t *)(puStack_35c + 0x24);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 200) = *(uint32_t *)(puStack_35c + 0x28);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xbc) = *(uint32_t *)(puStack_35c + 0x1c);
    puVar19 = (uint32_t *)(puStack_35c + 0x2c);
    uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar19);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xd0) = (short)uVar13;
    uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar19);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xcc) = (short)uVar13;
    uVar13 = gui_size_get_height((const GuiSize *)(const void *)puVar19);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xce) = (short)uVar13;
    *(uint16_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xd2) = 0;
    *(uint16_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xd4) = 0;
    *piVar21 = (int)&_cfg_2d8.auStack_c[0];
    piVar21[1] = (int)&_cfg_2d8.auStack_c[1];
    piVar21[2] = (int)&_cfg_2d8.auStack_24[0];
    piVar21[3] = (int)&_cfg_2d8.auStack_24[1];
    clamp_crop_to_sensor_bounds(param_1,(int)puStack_35c,uStack_30c,uStack_310,(ushort *)*piVar21,
                 (ushort *)piVar21[1],(uint *)piVar21[2],(uint *)piVar21[3]);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xdc) = *(uint32_t *)(param_5 + 0x20);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xe0) = *(uint32_t *)(param_5 + 0x24);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xe4) = *(uint32_t *)(param_5 + 0x28);
    *(uint32_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xd8) = *(uint32_t *)(param_5 + 0x1c);
    uVar13 = gui_size_get_width((const GuiSize *)(const void *)puVar18);
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xec) = (short)uVar13;
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xe8) = (short)uStack_30c;
    *(short *)(_cfg_2d8.auStack_2bc + iVar10 + 0xea) = (short)uStack_310;
    *(uint16_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xee) = uStack_302;
    *(uint16_t *)(_cfg_2d8.auStack_2bc + iVar10 + 0xf0) = uStack_306;
    _cfg_2d8.auStack_1c[0] = 0;
    _cfg_2d8.auStack_1c[1] = 0;
    _cfg_2d8.auStack_1c[2] = 0;
    _cfg_2d8.auStack_1c[3] = 0;
    bVar2 = DAT_105b94e1[iVar20];
    bVar3 = DAT_105b94e2[iVar20];
    bVar1 = DAT_105b94e0[iVar20];
    uVar13 = ctx->field_0x4c;
    *(uint16_t *)((int)piVar21 + 2) = _cfg_2d8.auStack_c[1];
    *(int **)((int)piVar21 + 4) = &_cfg_2d8.auStack_24[0];
    *(int **)((int)piVar21 + 8) = &_cfg_2d8.auStack_24[1];
    *(uint32_t **)((int)piVar21 + 0xc) = &_cfg_2d8.auStack_1c[0];
    *(uint32_t **)((int)piVar21 + 0x10) = &_cfg_2d8.auStack_1c[1];
    *(uint32_t **)((int)piVar21 + 0x14) = &_cfg_2d8.auStack_1c[2];
    *(uint32_t **)((int)piVar21 + 0x18) = &_cfg_2d8.auStack_1c[3];
    *(ushort *)((int)piVar21 + 0x1e) = (ushort)bVar1;
    *(ushort *)((int)piVar21 + 0x22) = (ushort)bVar2;
    *(ushort *)((int)piVar21 + 0x26) = (ushort)bVar3;
    iVar10 = compute_six_fixed_point_values(uVar13,piVar5,&_cfg_2d8.uStack_2d8,_cfg_2d8.auStack_c[0],*(uint16_t *)((int)piVar21 + 2),
                          *(int **)((int)piVar21 + 4),*(int **)((int)piVar21 + 8),
                          *(int **)((int)piVar21 + 0xc),*(int **)((int)piVar21 + 0x10),
                          *(int **)((int)piVar21 + 0x14),*(int **)((int)piVar21 + 0x18),
                          *(uint16_t *)((int)piVar21 + 0x1e),*(uint16_t *)((int)piVar21 + 0x22),
                          *(uint16_t *)((int)piVar21 + 0x26));
    if (iVar10 != 0) {
      playback_viewport_update_overlay_rect((PlaybackViewport *)(uintptr_t)(param_3),piVar5,0,0,_cfg_2d8.auStack_c[1],
                                       (uint32_t)_cfg_2d8.auStack_24[0],(uint32_t)_cfg_2d8.auStack_24[1],
                                       _cfg_2d8.auStack_1c[0],_cfg_2d8.auStack_1c[1],
                                       (int)_cfg_2d8.auStack_1c[2],(int)_cfg_2d8.auStack_1c[3]);
      cls_105b9458_delete((cls_105b9458 *)_cfg_2d8.auStack_2bc,2);
      return iVar10;
    }
  }
code_r0x104c6de0:
  cls_105b9458_delete((cls_105b9458 *)_cfg_2d8.auStack_2bc,2);
  return 0;
}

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

/* WARNING: Type propagation algorithm not settling */

int process_sensor_readout_request(int param_1,uint32_t *param_2,int param_3,int param_4,uint32_t param_5,
                int param_6)

{
  viewport_crop_ctx *ctx = (viewport_crop_ctx *)(uintptr_t)param_1;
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
  ctx->status_flag_0x219 = 0;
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
      ctx->status_flag_0x219 = 1;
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
    iVar6 = register_two_pointers_with_flags(ctx->field_0x4c,_cfg_2ec.auStack_b8 + 3,&_cfg_90.auStack_90[0]);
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

/* @k10d search_and_apply_zoom_factor @ 0x104c73fa
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 233_menu_settings_init (unit names are model-proposed)
 * purpose:
 *   Iteratively doubles a zoom factor to find a valid configuration, then applies it to
 *   sensor/AF parameters.
 * summary:
 *   The function initializes a local object and enters a loop that doubles a factor
 *   (starting at 2) up to 8. It uses this factor to scale values derived from param_3
 *   (offsets 0x50/0x52) and checks validity via test_two_mmio_writes. Upon finding a valid
 *   factor, it constructs a parameter structure (piVar19) containing scaled coordinates and
 *   calls clamp_crop_to_sensor_bounds and compute_six_fixed_point_values, likely to
 *   configure the image pipeline or AF system with the new zoom/region settings. It sets a
 *   flag at param_1+0x219 on success.
 * @end */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int search_and_apply_zoom_factor(int param_1,uint32_t *param_2,int param_3,int param_4,int param_5,int param_6)

{
  viewport_crop_ctx *ctx = (viewport_crop_ctx *)(uintptr_t)param_1;
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint16_t uVar4;
  uint uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint uVar8;
  uint32_t uVar9;
  int iVar10;
  int iVar11;
  void **ppuVar12;
  int iVar13;
  int iVar14;
  uint32_t *puVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int *piVar20;
  uint8_t local_394 [40];
  uint32_t auStack_2e4 [3];
  struct {   /* stock frame layout: SP-0x2d8 .. SP-0xbc (0x21c bytes) */
    cls_105b9458 cStack_2d8;  /* +0x00 */
    uint32_t auStack_c4[2];  /* +0x214 */
  
  uint8_t tail_[16];
} _cfg_2d8;
  struct {   /* stock frame layout: SP-0xbc .. SP-0x7c (0x40 bytes; includes auStack_88 + local_84) */
    uint32_t auStack_bc[4];
    uint16_t uStack_ac;
    uint16_t uStack_aa;
    uint16_t uStack_a8;
    uint16_t uStack_a6;
    uint16_t uStack_a4;
    uint8_t pad_a2[2];
    uint32_t auStack_a0[4];
    uint16_t uStack_90;
    uint16_t uStack_8e;
    uint16_t uStack_8c;
    uint16_t uStack_8a;
    uint16_t auStack_88[2];
    uint8_t local_84[8];
  } _cfg_bc;
  struct {   /* stock frame layout: SP-0x7c .. SP-0x62 (0x1a bytes) */
    uint32_t auStack_7c[4];
    uint16_t uStack_6c;
    uint16_t uStack_6a;
    uint16_t uStack_68;
    uint16_t uStack_66;
    uint16_t uStack_64;
  
  uint8_t tail_[2];
} _cfg_7c;
  struct {   /* stock frame layout: SP-0x60 .. SP-0x3c (0x24 bytes; includes local_44) */
    uint32_t auStack_60[4];
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t auStack_48[2];
    uint32_t local_44[2];
  } _cfg_60;
  uint32_t auStack_3c[6];
  struct {   /* stock frame layout: SP-0x24 .. SP-0x8 (0x1c bytes) */
    uint uStack_24;  /* +0x00 */
    uint auStack_20[5];  /* +0x04 */
    uint16_t auStack_c[2];  /* +0x18 */
  } _cfg_24;
  
  piVar20 = (int *)local_394;
  ctx->status_flag_0x219 = 0;
  cls_105b9458_new(&_cfg_2d8.cStack_2d8);
  uVar5 = rt_negate_signed_integer((uint)*(ushort *)(param_3 + 0x50));
  uVar6 = compare_version_fields(0x43800000,uVar5);
  uVar5 = rt_negate_signed_integer((uint)*(ushort *)(param_3 + 0x52));
  uVar7 = compare_version_fields(0x43800000,uVar5);
  uVar5 = 2;
  while( true ) {
    uVar8 = rt_negate_signed_integer(uVar5);
    uVar9 = compute_float_division(uVar8,uVar6);
    iVar10 = test_two_mmio_writes(param_1,uVar9);
    uVar9 = compute_float_division(uVar7,uVar8);
    iVar11 = test_two_mmio_writes(param_1,uVar9);
    if ((iVar10 != 0) && (iVar11 != 0)) break;
    uVar5 = uVar5 * 2;
    if (10 < (int)uVar5) goto LAB_104c7df2;
  }
  gui_size_new_default((GuiSize *)(void *)_cfg_2d8.auStack_c4);
  iVar10 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  gui_size_set_width((GuiSize *)(void *)_cfg_2d8.auStack_c4, iVar10 * uVar5);
  iVar10 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  gui_size_set_height((GuiSize *)(void *)_cfg_2d8.auStack_c4, iVar10 * uVar5);
  iVar10 = compute_buffer_size_and_init(&_cfg_2d8.cStack_2d8,_cfg_2d8.auStack_c4,2);
  if (iVar10 == 0) {
    if (_cfg_2d8.cStack_2d8.field_0x10 == 2) {
      ctx->status_flag_0x219 = 1;
    }
  }
  else {
    _cfg_bc.uStack_ac = 0;
    _cfg_bc.uStack_aa = 0;
    _cfg_bc.uStack_a8 = 0;
    _cfg_bc.uStack_a6 = 0;
    _cfg_bc.uStack_a4 = 0;
    _cfg_bc.auStack_bc[1] = _cfg_2d8.cStack_2d8.field_0x20;
    _cfg_bc.auStack_bc[2] = _cfg_2d8.cStack_2d8.field_0x24;
    _cfg_bc.auStack_bc[3] = _cfg_2d8.cStack_2d8.field_0x28;
    _cfg_bc.auStack_bc[0] = _cfg_2d8.cStack_2d8.field_0x1c;
    ppuVar12 = (void **)&_cfg_2d8.cStack_2d8.field_0x2c;
    uVar6 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
    _cfg_bc.uStack_a8 = (uint16_t)uVar6;
    uVar6 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
    _cfg_bc.uStack_ac = (uint16_t)uVar6;
    uVar6 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
    iVar10 = param_6 * 3;
    _cfg_bc.uStack_aa = (short)uVar6;
    _cfg_bc.uStack_a6 = 0;
    _cfg_bc.uStack_a4 = 0;
    uVar6 = ctx->field_0x4c;
    bVar2 = DAT_105b94e1[iVar10];
    bVar1 = DAT_105b94e0[iVar10];
    *(ushort *)((int)piVar20 + 2) = (ushort)(byte)DAT_105b94e2[iVar10];
    forward_event_with_payload(uVar6,&_cfg_bc.auStack_bc[0],(ushort)bVar1,(ushort)bVar2,*(uint16_t *)((int)piVar20 + 2));
    _cfg_bc.uStack_90 = 0;
    _cfg_bc.uStack_8e = 0;
    _cfg_bc.uStack_8c = 0;
    _cfg_bc.uStack_8a = 0;
    _cfg_bc.auStack_88[0] = 0;
    _cfg_bc.auStack_a0[1] = *(uint32_t *)(param_4 + 0x20);
    _cfg_bc.auStack_a0[2] = *(uint32_t *)(param_4 + 0x24);
    _cfg_bc.auStack_a0[3] = *(uint32_t *)(param_4 + 0x28);
    _cfg_bc.auStack_a0[0] = *(uint32_t *)(param_4 + 0x1c);
    puVar15 = (uint32_t *)(param_4 + 0x2c);
    uVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
    _cfg_bc.uStack_8c = (uint16_t)uVar6;
    uVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
    _cfg_bc.uStack_90 = (uint16_t)uVar6;
    uVar6 = gui_size_get_height((const GuiSize *)(const void *)puVar15);
    _cfg_bc.uStack_8e = (uint16_t)uVar6;
    _cfg_bc.uStack_8a = 0;
    _cfg_bc.auStack_88[0] = 0;
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_bc.local_84),(PlaybackViewport *)(uintptr_t)((void *)param_3));
    iVar11 = 8;
    do {
      iVar16 = iVar11 + -4;
      *(uint32_t *)((int)auStack_2e4 + iVar11) = *(uint32_t *)((int)_cfg_bc.auStack_88 + iVar11);
      iVar11 = iVar16;
    } while (iVar16 != 0);
    puVar15 = auStack_2e4 + 1;
    iVar16 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
    gui_size_delete((GuiSize *)(void *)puVar15, 2);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_bc.local_84),(PlaybackViewport *)(uintptr_t)((void *)param_3));
    iVar11 = 8;
    do {
      iVar17 = iVar11 + -4;
      *(uint32_t *)((int)auStack_2e4 + iVar11) = *(uint32_t *)((int)_cfg_bc.auStack_88 + iVar11);
      iVar11 = iVar17;
    } while (iVar17 != 0);
    iVar17 = gui_size_get_height((const GuiSize *)(const void *)puVar15);
    gui_size_delete((GuiSize *)(void *)puVar15, 2);
    iVar13 = gui_size_get_width((const GuiSize *)(const void *)_cfg_2d8.auStack_c4);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_bc.local_84),(PlaybackViewport *)(uintptr_t)((void *)param_3));
    iVar11 = 8;
    do {
      iVar18 = iVar11 + -4;
      *(uint32_t *)((int)auStack_2e4 + iVar11) = *(uint32_t *)((int)_cfg_bc.auStack_88 + iVar11);
      iVar11 = iVar18;
    } while (iVar18 != 0);
    iVar18 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
    gui_size_delete((GuiSize *)(void *)puVar15, 2);
    iVar14 = gui_size_get_height((const GuiSize *)(const void *)_cfg_2d8.auStack_c4);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_bc.local_84),(PlaybackViewport *)(uintptr_t)((void *)param_3));
    iVar11 = 8;
    do {
      iVar19 = iVar11 + -4;
      *(uint32_t *)((int)auStack_2e4 + iVar11) = *(uint32_t *)((int)_cfg_bc.auStack_88 + iVar11);
      iVar11 = iVar19;
    } while (iVar19 != 0);
    iVar11 = gui_size_get_height((const GuiSize *)(const void *)puVar15);
    gui_size_delete((GuiSize *)(void *)puVar15, 2);
    _cfg_24.auStack_c[0] = (short)((int)(uint)*(ushort *)(param_3 + 0x50) / (int)uVar5);
    _cfg_24.auStack_c[1] = (short)((int)(uint)*(ushort *)(param_3 + 0x52) / (int)uVar5);
    auStack_3c[0] = *(uint32_t *)(param_3 + 0x38);
    auStack_3c[1] = *(uint32_t *)(param_3 + 0x3c);
    auStack_3c[2] = 0;
    auStack_3c[3] = 0;
    auStack_3c[4] = 0;
    auStack_3c[5] = 0;
    *piVar20 = (int)&_cfg_24.auStack_c[0];
    piVar20[1] = (int)&_cfg_24.auStack_c[1];
    piVar20[2] = (int)&auStack_3c[0];
    piVar20[3] = (int)&auStack_3c[1];
    clamp_crop_to_sensor_bounds(param_1,param_4,iVar16 * uVar5 & 0xffff,iVar17 * uVar5 & 0xffff,(ushort *)*piVar20,
                 (ushort *)piVar20[1],(uint *)piVar20[2],(uint *)piVar20[3]);
    uVar6 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
    _cfg_bc.uStack_a8 = (short)uVar6;
    _cfg_bc.uStack_ac = (short)(iVar16 * uVar5);
    _cfg_bc.uStack_aa = (short)(iVar17 * uVar5);
    _cfg_bc.uStack_a6 = (short)(iVar13 - iVar18 * uVar5 >> 1);
    _cfg_bc.uStack_a4 = (short)(iVar14 - iVar11 * uVar5 >> 1);
    bVar2 = DAT_105b94e1[iVar10];
    bVar3 = DAT_105b94e2[iVar10];
    uVar6 = ctx->field_0x4c;
    bVar1 = DAT_105b94e0[iVar10];
    *(uint16_t *)((int)piVar20 + 2) = _cfg_24.auStack_c[1];
    *(uint32_t **)((int)piVar20 + 4) = &auStack_3c[0];
    *(uint32_t **)((int)piVar20 + 8) = &auStack_3c[1];
    *(uint32_t **)((int)piVar20 + 0xc) = &auStack_3c[2];
    *(uint32_t **)((int)piVar20 + 0x10) = &auStack_3c[3];
    *(uint32_t **)((int)piVar20 + 0x14) = &auStack_3c[4];
    *(uint32_t **)((int)piVar20 + 0x18) = &auStack_3c[5];
    *(ushort *)((int)piVar20 + 0x1e) = (ushort)bVar1;
    *(ushort *)((int)piVar20 + 0x22) = (ushort)bVar2;
    *(ushort *)((int)piVar20 + 0x26) = (ushort)bVar3;
    iVar10 = compute_six_fixed_point_values(uVar6,&_cfg_bc.auStack_a0[0],&_cfg_bc.auStack_bc[0],_cfg_24.auStack_c[0],*(uint16_t *)((int)piVar20 + 2),
                          *(int **)((int)piVar20 + 4),*(int **)((int)piVar20 + 8),
                          *(int **)((int)piVar20 + 0xc),*(int **)((int)piVar20 + 0x10),
                          *(int **)((int)piVar20 + 0x14),*(int **)((int)piVar20 + 0x18),
                          *(uint16_t *)((int)piVar20 + 0x1e),*(uint16_t *)((int)piVar20 + 0x22),
                          *(uint16_t *)((int)piVar20 + 0x26));
    if (iVar10 != 0) {
      iVar10 = compute_buffer_size_and_init((void *)param_5,param_2,2);
      if (iVar10 == 0) {
        if (*(int *)(param_5 + 0x10) == 2) {
          ctx->status_flag_0x219 = 1;
        }
      }
      else {
        _cfg_7c.uStack_6c = 0;
        _cfg_7c.uStack_6a = 0;
        _cfg_7c.uStack_68 = 0;
        _cfg_7c.uStack_66 = 0;
        _cfg_7c.uStack_64 = 0;
        /* stock 0x104c7b7e..0x104c7ba6 (dropped by Ghidra deadcode elimination): copy Stage-1 YUV buffer pointers */
        _cfg_7c.auStack_7c[1] = _cfg_2d8.cStack_2d8.field_0x20;
        _cfg_7c.auStack_7c[2] = _cfg_2d8.cStack_2d8.field_0x24;
        _cfg_7c.auStack_7c[3] = _cfg_2d8.cStack_2d8.field_0x28;
        _cfg_7c.auStack_7c[0] = _cfg_2d8.cStack_2d8.field_0x1c;
        uVar6 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
        _cfg_7c.uStack_68 = (uint16_t)uVar6;
        uVar6 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
        _cfg_7c.uStack_6c = (uint16_t)uVar6;
        uVar6 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
        _cfg_7c.uStack_6a = (uint16_t)uVar6;
        _cfg_7c.uStack_66 = 0;
        _cfg_7c.uStack_64 = _cfg_7c.uStack_66;
        _cfg_24.uStack_24 = gui_size_get_width((const GuiSize *)(const void *)_cfg_2d8.auStack_c4);
        _cfg_24.uStack_24 = _cfg_24.uStack_24 >> 1;
        _cfg_24.auStack_20[0] = gui_size_get_height((const GuiSize *)(const void *)_cfg_2d8.auStack_c4);
        _cfg_24.auStack_20[0] = _cfg_24.auStack_20[0] >> 1;
        _cfg_24.auStack_20[1] = 0;
        _cfg_24.auStack_20[2] = 0;
        _cfg_24.auStack_20[3] = 0;
        _cfg_24.auStack_20[4] = 0;
        _cfg_60.uStack_50 = 0;
        _cfg_60.auStack_60[1] = *(uint32_t *)(param_5 + 0x20);
        _cfg_60.auStack_60[2] = *(uint32_t *)(param_5 + 0x24);
        _cfg_60.auStack_60[3] = *(uint32_t *)(param_5 + 0x28);
        _cfg_60.auStack_60[0] = *(uint32_t *)(param_5 + 0x1c);
        _cfg_60.uStack_4e = _cfg_60.uStack_50;
        _cfg_60.uStack_4c = _cfg_60.uStack_50;
        _cfg_60.uStack_4a = _cfg_60.uStack_50;
        _cfg_60.auStack_48[0] = _cfg_60.uStack_50;
        uVar6 = gui_size_get_width((const GuiSize *)(const void *)(param_5 + 0x2c));
        _cfg_60.uStack_4c = (uint16_t)uVar6;
        copy_two_words_from_param2((int)_cfg_bc.local_84,param_5);
        iVar10 = 8;
        do {
          iVar11 = iVar10 + -4;
          *(uint32_t *)((int)_cfg_60.auStack_48 + iVar10) = *(uint32_t *)((int)_cfg_bc.auStack_88 + iVar10);
          iVar10 = iVar11;
        } while (iVar11 != 0);
        uVar6 = gui_size_get_width((const GuiSize *)(const void *)_cfg_60.local_44);
        _cfg_60.uStack_50 = (uint16_t)uVar6;
        gui_size_delete((GuiSize *)(void *)_cfg_60.local_44, 2);
        copy_two_words_from_param2((int)_cfg_60.local_44,param_5);
        uVar6 = gui_size_get_height((const GuiSize *)(const void *)_cfg_60.local_44);
        _cfg_60.uStack_4e = (uint16_t)uVar6;
        gui_size_delete((GuiSize *)(void *)_cfg_60.local_44, 2);
        _cfg_60.uStack_4a = 0;
        _cfg_60.auStack_48[0] = 0;
        uVar6 = ctx->field_0x4c;
        uVar4 = (uint16_t)((uVar5 & 0xff) << 8);
        *(uint16_t *)((int)piVar20 + 2) = uVar4;
        *(uint **)((int)piVar20 + 4) = &_cfg_24.uStack_24;
        *(uint **)((int)piVar20 + 8) = _cfg_24.auStack_20;
        *(uint **)((int)piVar20 + 0xc) = _cfg_24.auStack_20 + 1;
        *(uint **)((int)piVar20 + 0x10) = _cfg_24.auStack_20 + 2;
        *(uint **)((int)piVar20 + 0x14) = _cfg_24.auStack_20 + 3;
        *(uint **)((int)piVar20 + 0x18) = _cfg_24.auStack_20 + 4;
        *(uint16_t *)((int)piVar20 + 0x1e) = 0;
        *(uint16_t *)((int)piVar20 + 0x22) = 0x80;
        *(uint16_t *)((int)piVar20 + 0x26) = 0x80;
        iVar10 = compute_six_fixed_point_values(uVar6,_cfg_7c.auStack_7c,&_cfg_60.auStack_60[0],uVar4,*(uint16_t *)((int)piVar20 + 2),
                              *(int **)((int)piVar20 + 4),*(int **)((int)piVar20 + 8),
                              *(int **)((int)piVar20 + 0xc),*(int **)((int)piVar20 + 0x10),
                              *(int **)((int)piVar20 + 0x14),*(int **)((int)piVar20 + 0x18),
                              *(uint16_t *)((int)piVar20 + 0x1e),
                              *(uint16_t *)((int)piVar20 + 0x22),
                              *(uint16_t *)((int)piVar20 + 0x26));
        if (iVar10 != 0) {
          playback_viewport_update_overlay_rect((PlaybackViewport *)(uintptr_t)(param_3),&_cfg_bc.auStack_a0[0],0,0,_cfg_24.auStack_c[1],
                                           auStack_3c[0],auStack_3c[1],auStack_3c[2],auStack_3c[3],
                                           (int)auStack_3c[4],(int)auStack_3c[5]);
          gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_c4, 2);
          cls_105b9458_delete(&_cfg_2d8.cStack_2d8,2);
          return iVar10;
        }
      }
    }
  }
  gui_size_delete((GuiSize *)(void *)_cfg_2d8.auStack_c4, 2);
LAB_104c7df2:
  cls_105b9458_delete(&_cfg_2d8.cStack_2d8,2);
  return 0;
}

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

uint32_t
process_two_buffer_pairs(int param_1,uint32_t *param_2,void *param_3,int param_4,int param_5,int param_6)

{
  viewport_crop_ctx *ctx = (viewport_crop_ctx *)(uintptr_t)param_1;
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
  ctx->status_flag_0x219 = 0;
  cls_105b9458_new(&_cfg_264.cStack_264);
  gui_size_new((GuiSize *)(void *)_cfg_264.auStack_50, 0x3c0, 0x280);
  iVar3 = compute_buffer_size_and_init(&_cfg_264.cStack_264,_cfg_264.auStack_50,2);
  if (iVar3 == 0) {
    if (_cfg_264.cStack_264.field_0x10 == 2) {
      ctx->status_flag_0x219 = 1;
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
    iVar3 = register_two_pointers_with_flags(ctx->field_0x4c,&_cfg_48.auStack_48[0],&_cfg_48.auStack_2c[0]);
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
        uVar10 = ctx->field_0x4c;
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
        uVar4 = register_two_pointers_with_flags(ctx->field_0x4c,&_cfg_48.auStack_48[0],&_cfg_48.auStack_2c[0]);
        gui_size_delete((GuiSize *)(void *)_cfg_264.auStack_50, 2);
        cls_105b9458_delete(&_cfg_264.cStack_264,2);
        return uVar4;
      }
      if (*(int *)(param_5 + 0x10) == 2) {
        ctx->status_flag_0x219 = 1;
      }
    }
  }
  gui_size_delete((GuiSize *)(void *)_cfg_264.auStack_50, 2);
  cls_105b9458_delete(&_cfg_264.cStack_264,2);
  return 0;
}

/* @k10d clamp_crop_to_sensor_bounds @ 0x104c830e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 233_menu_settings_init (unit names are model-proposed)
 * purpose:
 *   Adjusts a crop rectangle's size and offset to fit within the sensor's active area.
 * summary:
 *   Takes a crop width/height (param_3/4) and top-left offset (param_5/6), and clamps them
 *   against the sensor dimensions returned by
 *   return_first_word_1045c514/read_struct_field_at_offset_4. It updates the output
 *   pointers with the adjusted crop size and offset, ensuring the crop does not exceed the
 *   sensor boundaries.
 * @end */

/* WARNING: Instruction at (ram,0x104c83f6) overlaps instruction at (ram,0x104c83f4)
    */

__attribute__((noinline, noipa)) void clamp_crop_to_sensor_bounds(uint32_t param_1,int param_2,uint param_3,uint param_4,ushort *param_5,
                 ushort *param_6,uint *param_7,uint *param_8)

{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uStack_20;
  
  uVar3 = *param_5;
  uVar10 = (uint)uVar3;
  uVar4 = *param_6;
  uVar9 = (uint)uVar4;
  uStack_20 = *param_7;
  uVar11 = *param_8;
  uVar1 = param_3 * uVar10 >> 8;
  if (param_3 * uVar10 + uVar1 * -0x100 != 0) {
    uVar1 = uVar1 + 1;
  }
  uVar2 = param_4 * uVar9 >> 8;
  if (param_4 * uVar9 + uVar2 * -0x100 != 0) {
    uVar2 = uVar2 + 1;
  }
  uVar6 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar6 = uVar6 & 0xffff;
  uVar7 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar7 = uVar7 & 0xffff;
  if (uVar6 <= (uVar1 + 1 & 0xfffffffe)) {
    uStack_20 = uVar6 >> 1;
  }
  if (uVar7 <= (uVar2 + 1 & 0xfffffffe)) {
    uVar11 = uVar7 >> 1;
  }
  uVar1 = uVar1 + 1 >> 1;
  iVar5 = uStack_20 - uVar1;
  uVar1 = uVar1 + uStack_20;
  uVar2 = uVar2 + 1 >> 1;
  iVar8 = uVar11 - uVar2;
  uVar2 = uVar2 + uVar11;
  if (uVar10 < 0x100) {
    if ((iVar5 < 0) || ((int)(uVar6 - 2) < (int)uVar1)) {
      if (uVar6 == uStack_20 * 2) {
        iVar5 = 2;
        if (0x7f < uVar10) {
          iVar5 = 1;
        }
        uVar1 = (uVar6 - iVar5) * 0x100;
        goto LAB_104c84c0;
      }
      if (iVar5 < 0) {
        if ((int)(uVar6 - 2) < (int)uVar1) {
          uStack_20 = uVar6 >> 1;
          if (uVar10 < 0x80) {
            iVar5 = 2;
          }
          else {
            iVar5 = 1;
          }
          uVar1 = (uVar6 - iVar5) * 0x100;
          goto LAB_104c84c0;
        }
      }
      else if (uVar1 == uVar6 - 1) {
        if (iVar5 < 1) {
          uStack_20 = uVar6 >> 1;
          if (uVar10 < 0x80) {
            iVar5 = 2;
          }
          else {
            iVar5 = 1;
          }
          uVar1 = (uVar6 - iVar5) * 0x100;
          goto LAB_104c84c0;
        }
        uStack_20 = uStack_20 - 1;
      }
      else if (uVar1 == uVar6) {
        if (iVar5 < 2) {
          if (uVar10 < 0x80) {
            iVar5 = 2;
          }
          else {
            iVar5 = 1;
          }
          uVar1 = (uVar6 - iVar5) * 0x100;
          goto code_r0x104c84be;
        }
        uStack_20 = uStack_20 - 2;
      }
    }
  }
  else if ((iVar5 < 0) || ((int)uVar6 < (int)uVar1)) {
    if (uVar6 == uStack_20 * 2) {
      uVar1 = uVar6 << 8;
    }
    else {
      if ((-1 < iVar5) || ((int)uVar1 <= (int)uVar6)) goto LAB_104c8508;
      uVar1 = uVar6 << 8;
code_r0x104c84be:
      uStack_20 = uVar6 >> 1;
    }
LAB_104c84c0:
    uVar3 = (ushort)(uVar1 / param_3);
  }
LAB_104c8508:
  if (uVar9 < 0x100) {
    if ((-1 < iVar8) && ((int)uVar2 <= (int)(uVar7 - 2))) goto LAB_104c85fc;
    if (uVar7 == uVar11 * 2) {
      iVar5 = 2;
      if (0x7f < uVar9) {
        iVar5 = 1;
      }
      uVar7 = uVar7 - iVar5;
    }
    else if (iVar8 < 0) {
      if ((int)uVar2 <= (int)(uVar7 - 2)) goto LAB_104c85fc;
      uVar11 = uVar7 >> 1;
      if (uVar9 < 0x80) {
        iVar5 = 2;
      }
      else {
        iVar5 = 1;
      }
      uVar7 = uVar7 - iVar5;
    }
    else if (uVar2 == uVar7 - 1) {
      if (0 < iVar8) {
        uVar11 = uVar11 - 1;
        goto LAB_104c85fc;
      }
      uVar11 = uVar7 >> 1;
      if (uVar9 < 0x80) {
        iVar5 = 2;
      }
      else {
        iVar5 = 1;
      }
      uVar7 = uVar7 - iVar5;
    }
    else {
      if (uVar2 != uVar7) goto LAB_104c85fc;
      if (1 < iVar8) {
        uVar11 = uVar11 - 2;
        goto LAB_104c85fc;
      }
      uVar11 = uVar7 >> 1;
      if (uVar9 < 0x80) {
        iVar5 = 2;
      }
      else {
        iVar5 = 1;
      }
      uVar7 = uVar7 - iVar5;
    }
  }
  else {
    if ((-1 < iVar8) && ((int)uVar2 <= (int)uVar7)) goto LAB_104c85fc;
    if (uVar7 != uVar11 * 2) {
      if ((-1 < iVar8) || ((int)uVar2 <= (int)uVar7)) goto LAB_104c85fc;
      uVar11 = uVar7 >> 1;
    }
  }
  uVar4 = (ushort)((uVar7 << 8) / param_4);
LAB_104c85fc:
  *param_5 = uVar3;
  *param_6 = uVar4;
  *param_7 = uStack_20;
  *param_8 = uVar11;
  return;
}

/* @k10d copy_two_region_blocks @ 0x104c8616
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 233_menu_settings_init (unit names are model-proposed)
 * purpose:
 *   Copies two rectangular byte regions from source buffers to destination buffers using
 *   unrolled loops.
 * summary:
 *   The function performs a series of MMIO-like or buffer operations via
 *   forward_event_with_payload and compute_six_fixed_point_values, then falls back to
 *   manual byte-copy loops for two 2D regions. It reads dimensions from
 *   return_first_word_1045c514/read_struct_field_at_offset_4, computes offsets, and copies
 *   bytes in chunks of 3 with remainder handling. It sets a flag at param_1+0x219 on
 *   success and cleans up temporary objects via cls_105b9458_delete.
 * @end */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int copy_two_region_blocks(int param_1,int param_2,void *param_3,int param_4)

{
  viewport_crop_ctx *ctx = (viewport_crop_ctx *)(uintptr_t)param_1;
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint32_t *puVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  void **ppuVar17;
  uint32_t uVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  uint16_t *puVar24_h;
  uint32_t *puVar24_w;
  uint32_t auStack_324[10];
  struct {   /* stock frame layout: SP-0x27c .. SP-0x60 (0x21c bytes) */
    cls_105b9458 cStack_27c;  /* +0x00 */
    uint32_t auStack_68[2];  /* +0x214 */
  
  uint8_t tail_[16];
} _cfg_27c;
  struct {   /* stock frame layout: SP-0x60 .. SP-0x46 (0x1a bytes) */
    uint32_t auStack_60[4];
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
  
  uint8_t tail_[2];
} _cfg_60;
  struct {   /* stock frame layout: SP-0x44 .. SP-0x2a (0x1a bytes) */
    uint32_t auStack_44[4];
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
  
  uint8_t tail_[2];
} _cfg_44;
  uint32_t auStack_28 [2];
  struct {   /* stock frame layout: SP-0x20 .. SP-0x8 (0x18 bytes) */
    int iStack_20;  /* +0x00 */
    int aiStack_1c[5];  /* +0x04 */
  } _cfg_20;
  
  
  puVar24_h = (uint16_t *)auStack_324;
  
  puVar24_w = (uint32_t *)auStack_324;
  ctx->status_flag_0x219 = 0;
  cls_105b9458_new(&_cfg_27c.cStack_27c);
  puVar13 = (uint32_t *)(param_2 + 0x2c);
  uVar14 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
  uVar15 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
  gui_size_new((GuiSize *)(void *)_cfg_27c.auStack_68, uVar14 & 0xffff, (int)(uVar15 & 0xffff) >> 1);
  iVar16 = compute_buffer_size_and_init(&_cfg_27c.cStack_27c,_cfg_27c.auStack_68,2);
  if (iVar16 == 0) {
    if (_cfg_27c.cStack_27c.field_0x10 == 2) {
      ctx->status_flag_0x219 = 1;
    }
  }
  else {
    _cfg_60.uStack_50 = 0;
    _cfg_60.uStack_4e = 0;
    _cfg_60.uStack_4c = 0;
    _cfg_60.uStack_4a = 0;
    _cfg_60.uStack_48 = 0;
    (*(int *)&_cfg_60.auStack_60[1]) = _cfg_27c.cStack_27c.field_0x20;
    (*(int *)&_cfg_60.auStack_60[2]) = _cfg_27c.cStack_27c.field_0x24;
    (*(int *)&_cfg_60.auStack_60[3]) = _cfg_27c.cStack_27c.field_0x28;
    _cfg_60.auStack_60[0] = _cfg_27c.cStack_27c.field_0x1c;
    ppuVar17 = (void **)&_cfg_27c.cStack_27c.field_0x2c;
    uVar18 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
    _cfg_60.uStack_4c = (uint16_t)uVar18;
    uVar18 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
    _cfg_60.uStack_50 = (uint16_t)uVar18;
    uVar18 = gui_size_get_height((const GuiSize *)(const void *)ppuVar17);
    _cfg_60.uStack_4e = (uint16_t)uVar18;
    _cfg_60.uStack_4a = 0;
    param_4 = param_4 * 3;
    uVar18 = ctx->field_0x4c;
    pbVar7 = DAT_105b94e0/*ROM*/ + param_4;
    bVar3 = DAT_105b94e1[param_4];
    bVar1 = *pbVar7;
    _cfg_60.uStack_48 = _cfg_60.uStack_4a;
    puVar24_h[1] = (ushort)(byte)DAT_105b94e2[param_4];
    forward_event_with_payload(uVar18,&_cfg_60.auStack_60[0],(ushort)bVar1,(ushort)bVar3,puVar24_h[1]);
    _cfg_44.uStack_34 = 0;
    (*(int *)&_cfg_44.auStack_44[1]) = *(int *)(param_2 + 0x20);
    (*(int *)&_cfg_44.auStack_44[2]) = *(int *)(param_2 + 0x24);
    (*(int *)&_cfg_44.auStack_44[3]) = *(int *)(param_2 + 0x28);
    _cfg_44.auStack_44[0] = *(uint32_t *)(param_2 + 0x1c);
    _cfg_44.uStack_32 = _cfg_44.uStack_34;
    _cfg_44.uStack_30 = _cfg_44.uStack_34;
    _cfg_44.uStack_2e = _cfg_44.uStack_34;
    _cfg_44.uStack_2c = _cfg_44.uStack_34;
    uVar18 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
    _cfg_44.uStack_30 = (uint16_t)uVar18;
    uVar18 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
    _cfg_44.uStack_34 = (uint16_t)uVar18;
    uVar18 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
    _cfg_44.uStack_32 = (uint16_t)uVar18;
    _cfg_44.uStack_2e = 0;
    _cfg_44.uStack_2c = _cfg_44.uStack_2e;
    uVar14 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
    _cfg_20.iStack_20 = (int)(uVar14 & 0xffff) >> 1;
    uVar14 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
    _cfg_20.aiStack_1c[0] = (int)(uVar14 & 0xffff) >> 1;
    _cfg_20.aiStack_1c[1] = 0;
    _cfg_20.aiStack_1c[2] = 0;
    _cfg_20.aiStack_1c[3] = 0;
    _cfg_20.aiStack_1c[4] = 0;
    bVar1 = *pbVar7;
    bVar3 = DAT_105b94e1[param_4];
    bVar4 = DAT_105b94e2[param_4];
    uVar18 = ctx->field_0x4c;
    puVar24_h[1] = 0x200;
    ((int * *)puVar24_w)[1] = &_cfg_20.iStack_20;
    ((int * *)puVar24_w)[2] = _cfg_20.aiStack_1c;
    ((int * *)puVar24_w)[3] = _cfg_20.aiStack_1c + 1;
    ((int * *)puVar24_w)[4] = _cfg_20.aiStack_1c + 2;
    ((int * *)puVar24_w)[5] = _cfg_20.aiStack_1c + 3;
    ((int * *)puVar24_w)[6] = _cfg_20.aiStack_1c + 4;
    puVar24_h[15] = (ushort)bVar1;
    puVar24_h[17] = (ushort)bVar3;
    puVar24_h[19] = (ushort)bVar4;
    iVar16 = compute_six_fixed_point_values(uVar18,&_cfg_44.auStack_44[0],&_cfg_60.auStack_60[0],0x100,puVar24_h[1],
                          ((int * *)puVar24_w)[1],((int * *)puVar24_w)[2],((int * *)puVar24_w)[3],
                          ((int * *)puVar24_w)[4],((int * *)puVar24_w)[5],
                          ((int * *)puVar24_w)[6],puVar24_h[15],
                          puVar24_h[17],puVar24_h[19]);
    if (iVar16 != 0) {
      uVar14 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
      uVar15 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
      gui_size_new((GuiSize *)(void *)auStack_28, uVar14 & 0xffff, uVar15 & 0xffff);
      iVar16 = compute_buffer_size_and_init(param_3,auStack_28,2);
      if (iVar16 == 0) {
        if (*(int *)((int)param_3 + 0x10) == 2) {
          ctx->status_flag_0x219 = 1;
        }
      }
      else {
        (*(int *)&_cfg_60.auStack_60[1]) = *(int *)((int)param_3 + 0x20);
        (*(int *)&_cfg_60.auStack_60[2]) = *(int *)((int)param_3 + 0x24);
        (*(int *)&_cfg_60.auStack_60[3]) = *(int *)((int)param_3 + 0x28);
        _cfg_60.auStack_60[0] = *(uint32_t *)((int)param_3 + 0x1c);
        puVar13 = (uint32_t *)((int)param_3 + 0x2c);
        uVar18 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
        _cfg_60.uStack_4c = (uint16_t)uVar18;
        uVar18 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
        _cfg_60.uStack_50 = (uint16_t)uVar18;
        uVar18 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
        _cfg_60.uStack_4e = (uint16_t)uVar18;
        _cfg_60.uStack_4a = 0;
        uVar18 = ctx->field_0x4c;
        bVar5 = DAT_105b94e1[param_4];
        bVar2 = *pbVar7;
        _cfg_60.uStack_48 = _cfg_60.uStack_4a;
        puVar24_h[1] = (ushort)(byte)DAT_105b94e2[param_4];
        forward_event_with_payload(uVar18,&_cfg_60.auStack_60[0],(ushort)bVar2,(ushort)bVar5,puVar24_h[1]);
        (*(int *)&_cfg_44.auStack_44[1]) = _cfg_27c.cStack_27c.field_0x20;
        (*(int *)&_cfg_44.auStack_44[2]) = _cfg_27c.cStack_27c.field_0x24;
        (*(int *)&_cfg_44.auStack_44[3]) = _cfg_27c.cStack_27c.field_0x28;
        _cfg_44.auStack_44[0] = _cfg_27c.cStack_27c.field_0x1c;
        uVar18 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
        _cfg_44.uStack_30 = (uint16_t)uVar18;
        uVar18 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
        _cfg_44.uStack_34 = (uint16_t)uVar18;
        uVar18 = gui_size_get_height((const GuiSize *)(const void *)ppuVar17);
        _cfg_44.uStack_32 = (uint16_t)uVar18;
        _cfg_44.uStack_2e = 0;
        _cfg_44.uStack_2c = _cfg_44.uStack_2e;
        uVar14 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
        _cfg_20.iStack_20 = (int)(uVar14 & 0xffff) >> 1;
        uVar14 = gui_size_get_height((const GuiSize *)(const void *)ppuVar17);
        _cfg_20.aiStack_1c[0] = (int)(uVar14 & 0xffff) >> 1;
        _cfg_20.aiStack_1c[1] = 0;
        _cfg_20.aiStack_1c[2] = 0;
        _cfg_20.aiStack_1c[3] = 0;
        _cfg_20.aiStack_1c[4] = 0;
        uVar18 = ctx->field_0x4c;
        puVar24_h[1] = 0x80;
        ((int * *)puVar24_w)[2] = _cfg_20.aiStack_1c;
        ((int * *)puVar24_w)[1] = &_cfg_20.iStack_20;
        ((int * *)puVar24_w)[3] = _cfg_20.aiStack_1c + 1;
        ((int * *)puVar24_w)[4] = _cfg_20.aiStack_1c + 2;
        ((int * *)puVar24_w)[5] = _cfg_20.aiStack_1c + 3;
        ((int * *)puVar24_w)[6] = _cfg_20.aiStack_1c + 4;
        puVar24_h[15] = (ushort)bVar1;
        puVar24_h[17] = (ushort)bVar3;
        puVar24_h[19] = (ushort)bVar4;
        iVar16 = compute_six_fixed_point_values(uVar18,&_cfg_44.auStack_44[0],&_cfg_60.auStack_60[0],0x100,puVar24_h[1],
                              ((int * *)puVar24_w)[1],((int * *)puVar24_w)[2],((int * *)puVar24_w)[3]
                              ,((int * *)puVar24_w)[4],((int * *)puVar24_w)[5],
                              ((int * *)puVar24_w)[6],puVar24_h[15],
                              puVar24_h[17],puVar24_h[19]);
        if (iVar16 != 0) {
          uVar14 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
          uVar15 = gui_size_get_height((const GuiSize *)(const void *)ppuVar17);
          uVar14 = (uVar14 & 0xffff) * ((uVar15 & 0xffff) - 1);
          uVar15 = uVar14 >> 2;
          iVar8 = _cfg_27c.cStack_27c.field_0x28 + uVar15;
          iVar20 = _cfg_27c.cStack_27c.field_0x20 + uVar14;
          iVar22 = _cfg_27c.cStack_27c.field_0x24 + uVar15;
          uVar14 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
          uVar15 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
          uVar14 = (uVar14 & 0xffff) * ((uVar15 & 0xffff) - 2);
          uVar15 = uVar14 >> 2;
          iVar9 = *(int *)((int)param_3 + 0x28) + uVar15;
          iVar21 = *(int *)((int)param_3 + 0x20) + uVar14;
          iVar23 = *(int *)((int)param_3 + 0x24) + uVar15;
          uVar14 = gui_size_get_width((const GuiSize *)(const void *)ppuVar17);
          uVar15 = uVar14 & 0xffff;
          uVar14 = (uVar14 & 0xffff) >> 2;
          iVar10 = 0;
          if (uVar15 != 0) {
            iVar19 = uVar15 - 3;
            if (2 < iVar19) {
              do {
                iVar11 = iVar10 + 1;
                *(uint8_t *)(iVar10 + iVar21) = *(uint8_t *)(iVar10 + iVar20);
                iVar6 = iVar21 + uVar15;
                *(uint8_t *)(iVar10 + iVar6) = *(uint8_t *)(iVar10 + iVar20);
                iVar12 = iVar10 + 2;
                *(uint8_t *)(iVar11 + iVar21) = *(uint8_t *)(iVar11 + iVar20);
                *(uint8_t *)(iVar11 + iVar6) = *(uint8_t *)(iVar11 + iVar20);
                iVar10 = iVar10 + 3;
                *(uint8_t *)(iVar12 + iVar21) = *(uint8_t *)(iVar12 + iVar20);
                iVar19 = iVar19 + -3;
                *(uint8_t *)(iVar12 + iVar6) = *(uint8_t *)(iVar12 + iVar20);
              } while (-1 < iVar19);
            }
            for (iVar19 = iVar19 + 2; -1 < iVar19; iVar19 = iVar19 + -1) {
              *(uint8_t *)(iVar21 + iVar10) = *(uint8_t *)(iVar20 + iVar10);
              *(uint8_t *)(iVar21 + uVar15 + iVar10) = *(uint8_t *)(iVar20 + iVar10);
              iVar10 = iVar10 + 1;
            }
          }
          iVar10 = 0;
          if (uVar14 != 0) {
            iVar20 = uVar14 - 3;
            if (2 < iVar20) {
              do {
                *(uint8_t *)(iVar10 + iVar23) = *(uint8_t *)(iVar22 + iVar10);
                iVar19 = iVar23 + uVar14;
                *(uint8_t *)(iVar10 + iVar19) = *(uint8_t *)(iVar10 + iVar22);
                iVar21 = iVar10 + 1;
                *(uint8_t *)(iVar21 + iVar23) = *(uint8_t *)(iVar22 + iVar21);
                *(uint8_t *)(iVar21 + iVar19) = *(uint8_t *)(iVar21 + iVar22);
                iVar21 = iVar10 + 2;
                *(uint8_t *)(iVar21 + iVar23) = *(uint8_t *)(iVar21 + iVar22);
                *(uint8_t *)(iVar21 + iVar19) = *(uint8_t *)(iVar21 + iVar22);
                iVar10 = iVar10 + 3;
                iVar20 = iVar20 + -3;
              } while (-1 < iVar20);
            }
            for (iVar20 = iVar20 + 2; -1 < iVar20; iVar20 = iVar20 + -1) {
              *(uint8_t *)(iVar23 + iVar10) = *(uint8_t *)(iVar22 + iVar10);
              *(uint8_t *)(iVar23 + uVar14 + iVar10) = *(uint8_t *)(iVar22 + iVar10);
              iVar10 = iVar10 + 1;
            }
          }
          iVar10 = 0;
          if (uVar14 != 0) {
            iVar20 = uVar14 - 3;
            if (2 < iVar20) {
              do {
                iVar20 = iVar20 + -3;
                *(uint8_t *)(iVar9 + iVar10) = *(uint8_t *)(iVar8 + iVar10);
                iVar22 = iVar9 + uVar14;
                *(uint8_t *)(iVar10 + iVar22) = *(uint8_t *)(iVar8 + iVar10);
                iVar21 = iVar10 + 1;
                *(uint8_t *)(iVar9 + iVar21) = *(uint8_t *)(iVar8 + iVar21);
                *(uint8_t *)(iVar21 + iVar22) = *(uint8_t *)(iVar8 + iVar21);
                iVar21 = iVar10 + 2;
                *(uint8_t *)(iVar21 + iVar9) = *(uint8_t *)(iVar8 + iVar21);
                *(uint8_t *)(iVar21 + iVar22) = *(uint8_t *)(iVar21 + iVar8);
                iVar10 = iVar10 + 3;
              } while (-1 < iVar20);
            }
            for (iVar20 = iVar20 + 2; -1 < iVar20; iVar20 = iVar20 + -1) {
              *(uint8_t *)(iVar9 + iVar10) = *(uint8_t *)(iVar8 + iVar10);
              *(uint8_t *)(iVar10 + iVar9 + uVar14) = *(uint8_t *)(iVar10 + iVar8);
              iVar10 = iVar10 + 1;
            }
          }
          gui_size_delete((GuiSize *)(void *)auStack_28, 2);
          gui_size_delete((GuiSize *)(void *)_cfg_27c.auStack_68, 2);
          cls_105b9458_delete(&_cfg_27c.cStack_27c,2);
          return iVar16;
        }
      }
      gui_size_delete((GuiSize *)(void *)auStack_28, 2);
    }
  }
  gui_size_delete((GuiSize *)(void *)_cfg_27c.auStack_68, 2);
  cls_105b9458_delete(&_cfg_27c.cStack_27c,2);
  return 0;
}

