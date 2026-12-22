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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "runtime_lib_ops.h"
#include "sensor_pipe_cmd_ops.h"
#include "sensor_pipe_buf_ops.h"

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int search_and_apply_zoom_factor(int param_1,uint32_t *param_2,int param_3,int param_4,int param_5,int param_6)

{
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
  *(uint8_t *)(param_1 + 0x219) = 0;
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
      *(uint8_t *)(param_1 + 0x219) = 1;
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
    uVar6 = *(uint32_t *)(param_1 + 0x4c);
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
    uVar6 = *(uint32_t *)(param_1 + 0x4c);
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
          *(uint8_t *)(param_1 + 0x219) = 1;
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
        uVar6 = *(uint32_t *)(param_1 + 0x4c);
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
