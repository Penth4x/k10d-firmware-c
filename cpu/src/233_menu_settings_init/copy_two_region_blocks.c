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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

int copy_two_region_blocks(int param_1,int param_2,void *param_3,int param_4)

{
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
  *(uint8_t *)(param_1 + 0x219) = 0;
  cls_105b9458_new(&_cfg_27c.cStack_27c);
  puVar13 = (uint32_t *)(param_2 + 0x2c);
  uVar14 = gui_size_get_width((const GuiSize *)(const void *)puVar13);
  uVar15 = gui_size_get_height((const GuiSize *)(const void *)puVar13);
  gui_size_new((GuiSize *)(void *)_cfg_27c.auStack_68, uVar14 & 0xffff, (int)(uVar15 & 0xffff) >> 1);
  iVar16 = compute_buffer_size_and_init(&_cfg_27c.cStack_27c,_cfg_27c.auStack_68,2);
  if (iVar16 == 0) {
    if (_cfg_27c.cStack_27c.field_0x10 == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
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
    uVar18 = *(uint32_t *)(param_1 + 0x4c);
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
    uVar18 = *(uint32_t *)(param_1 + 0x4c);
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
          *(uint8_t *)(param_1 + 0x219) = 1;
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
        uVar18 = *(uint32_t *)(param_1 + 0x4c);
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
        uVar18 = *(uint32_t *)(param_1 + 0x4c);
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
