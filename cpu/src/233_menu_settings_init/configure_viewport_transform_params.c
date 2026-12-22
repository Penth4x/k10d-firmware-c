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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "config_mgr_ops.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Instruction at (ram,0x104c64c2) overlaps instruction at (ram,0x104c64c0)
    */
/* WARNING: Type propagation algorithm not settling */

int configure_viewport_transform_params(int param_1,uint32_t *param_2,int param_3,uint8_t *param_4,int param_5,
                int param_6)

{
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
  *(uint8_t *)(param_1 + 0x219) = 0;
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
            *(uint8_t *)(param_1 + 0x219) = 1;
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
          iVar10 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),piVar5,&_cfg_2d8.uStack_2d8);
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
            if (*(char *)(param_1 + 0x6c) == '\0') {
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
      *(uint8_t *)(param_1 + 0x219) = 1;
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
    uVar13 = *(uint32_t *)(param_1 + 0x4c);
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
    uVar13 = *(uint32_t *)(param_1 + 0x4c);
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
