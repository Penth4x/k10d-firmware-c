/* @k10d compute_exposure_compensation @ 0x10369d26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 014_io_settings_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "gui_point.h"
#include "playback_viewport.h"
#include "runtime_lib_ops.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void compute_exposure_compensation(void *param_1)

{
  uint16_t uVar1;
  bool bVar2;
  bool bVar3;
  uint32_t *puVar4;
  uint32_t uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint32_t uVar12;
  void *pvVar13;
  int iVar14;
  uint16_t *puVar15_h;
  longlong lVar16;
  uint64_t uVar17;
  uint64_t uVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  /* stock frame offsets 0xd8..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_d8[2];
    uint8_t pad_0_[44];
    uint uStack_a4;
    uint8_t pad_1_[4];
    uint32_t uStack_9c;
    uint32_t uStack_98;
    uint8_t pad_2_[24];
    uint uStack_7c;
    uint uStack_78;
    uint8_t pad_3_[4];
    uint uStack_70;
    uint uStack_6c;
    uint uStack_68;
    uint uStack_64;
    uint64_t uStack_60;
    uint8_t auStack_58[4];
    uint32_t auStack_54[4];
    uint32_t auStack_44[7];
  } frame_;
  struct {   /* stock frame layout: SP-0x28 .. SP-0x8 (0x20 bytes) */
    uint32_t uStack_28;  /* +0x00 */
    uint32_t auStack_24[3];  /* +0x04 */
    uint8_t auStack_18[16];  /* +0x10 */
  } _cfg_28;
  
  
  puVar15_h = (uint16_t *)frame_.auStack_d8;
  uVar18 = uRam80004350;
  uVar17 = uRam80004358;
  if ((iRam80015b08 == 2) && (cRam80015d00 != '\0')) {
    copy_two_words_from_param2((int)_cfg_28.auStack_18,-0x7ffea510);
    iVar6 = 8;
    do {
      iVar14 = iVar6 + -4;
      *(uint32_t *)((int)frame_.auStack_54 + iVar6) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 8);
      iVar6 = iVar14;
    } while (iVar14 != 0);
    if (DAT_800043a0/*SDRAM*/ == '\0') {
      uVar5 = 5;
    }
    else {
      uVar5 = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/,0);
    }
    pvVar13 = (void *)((int)param_1 + 0x3c);
    playback_viewport_set_center_from_pt((void *)(uintptr_t)((int)(frame_.auStack_54 + 3)), (PlaybackViewport *)(uintptr_t)((uint32_t *)pvVar13));
    playback_viewport_get_pan_offset((void *)(uintptr_t)(_cfg_28.auStack_18),(PlaybackViewport *)(uintptr_t)((int)pvVar13));
    iVar6 = 8;
    do {
      iVar14 = iVar6 + -4;
      *(uint32_t *)((int)frame_.auStack_44 + iVar6) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 8);
      iVar6 = iVar14;
    } while (iVar14 != 0);
    playback_viewport_get_crop_origin((void *)(uintptr_t)((int)(_cfg_28.auStack_18)), (PlaybackViewport *)(uintptr_t)((uint32_t *)(pvVar13)));
    iVar6 = 8;
    do {
      iVar14 = iVar6 + -4;
      *(uint32_t *)((int)frame_.auStack_44 + iVar6 + 8U) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 8);
      iVar6 = iVar14;
    } while (iVar14 != 0);
    iVar6 = playback_viewport_can_pan_left((PlaybackViewport *)(uintptr_t)(pvVar13));
    iVar14 = playback_viewport_can_pan_right((PlaybackViewport *)(uintptr_t)(pvVar13));
    iVar7 = playback_viewport_can_pan_up((PlaybackViewport *)(uintptr_t)(pvVar13));
    iVar8 = playback_viewport_can_pan_down((PlaybackViewport *)(uintptr_t)(pvVar13));
    bVar2 = false;
    if ((iVar6 != 0) || (iVar14 != 0)) {
      bVar2 = true;
    }
    bVar3 = false;
    if ((iVar7 != 0) || (iVar8 != 0)) {
      bVar3 = true;
    }
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
    uVar10 = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
    puVar4 = frame_.auStack_54 + 1;
    uVar11 = gui_size_get_width((const GuiSize *)(const void *)puVar4);
    uVar12 = gui_size_get_height((const GuiSize *)(const void *)puVar4);
    uVar1 = *(uint16_t *)((uint)*(byte *)((int)param_1 + 0x2b0) * 2 + 0x10557b14/*ROM*/);
    ((int16_t *)puVar15_h)[1] = (short)uVar12;
    puVar15_h[3] = uVar1;
    playback_viewport_init((PlaybackViewport *)(uintptr_t)(pvVar13),uVar9 & 0xffff,uVar10 & 0xffff,uVar11 & 0xffff,puVar15_h[1]
                 ,puVar15_h[3]);
    playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(pvVar13),uVar5);
    if (*(char *)((int)param_1 + 0x2c1) == '\0') {
      uRam80004350 = 0x3fe0000000000000ULL;
      uRam80004358 = 0x3fe0000000000000ULL;
      if (bVar2) {
        if (iVar6 == 0) {
          uRam80004350 = 0;
        }
        else if (iVar14 == 0) {
          uRam80004350 = 0x3ff0000000000000ULL;
        }
        else {
          uVar18 = rt_itod((uint32_t)gui_point_get_x((const GuiPoint *)(const void *)(uintptr_t)(frame_.auStack_54 + 3)));
          uVar9 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 1));
          uVar17 = compute_lens_fw_crc32(uVar9);
          lVar16 = multiply_two_floats((uint)((ulonglong)uVar17 >> 0x20),(uint)uVar17,0x3fe00000,0);
          uVar19 = compare_64_bit_integers((uint)((ulonglong)uVar18 >> 0x20),(uint)uVar18,
                                (uint)((ulonglong)lVar16 >> 0x20),(uint)lVar16);
          iVar6 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 3));
          iVar14 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 1));
          uVar18 = compute_lens_fw_crc32(iVar6 - iVar14);
          frame_.uStack_9c = (uint32_t)(uVar19 >> 0x20);
          frame_.uStack_98 = (uint32_t)uVar19;
          uRam80004350 = multiply_fixed_point_values_105445a2(frame_.uStack_9c,frame_.uStack_98,(int)((ulonglong)uVar18 >> 0x20),
                                      (int)uVar18);
        }
      }
      if (bVar3) {
        if (iVar7 == 0) {
          uRam80004358 = 0;
        }
        else if (iVar8 == 0) {
          uRam80004358 = 0x3ff0000000000000ULL;
        }
        else {
          uVar18 = rt_itod((uint32_t)gui_point_get_y((const GuiPoint *)(const void *)(uintptr_t)(frame_.auStack_54 + 3)));
          uVar9 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 1));
          uVar17 = compute_lens_fw_crc32(uVar9);
          lVar16 = multiply_two_floats((uint)((ulonglong)uVar17 >> 0x20),(uint)uVar17,0x3fe00000,0);
          uVar19 = compare_64_bit_integers((uint)((ulonglong)uVar18 >> 0x20),(uint)uVar18,
                                (uint)((ulonglong)lVar16 >> 0x20),(uint)lVar16);
          iVar6 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 3));
          iVar14 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 1));
          uVar18 = compute_lens_fw_crc32(iVar6 - iVar14);
          uRam80004358 = multiply_fixed_point_values_105445a2((int)(uVar19 >> 0x20),(int)uVar19,
                                      (int)((ulonglong)uVar18 >> 0x20),(int)uVar18);
        }
      }
      *(uint8_t *)((int)param_1 + 0x2c1) = 1;
    }
    playback_viewport_get_disp_dim((void *)(uintptr_t)((int)(frame_.auStack_44 + 5)), (PlaybackViewport *)(uintptr_t)((int)(pvVar13)));
    playback_viewport_get_crop_origin((void *)(uintptr_t)((int)(&_cfg_28.uStack_28)), (PlaybackViewport *)(uintptr_t)((uint32_t *)(pvVar13)));
    lVar16 = multiply_two_floats((uint32_t)(uRam80004350 >> 32),(uint32_t)uRam80004350,0x408f4000,0);
    iVar6 = normalize_fixed_point_value_105448ac((uint)((ulonglong)lVar16 >> 0x20),(uint)lVar16);
    if (iVar6 == 0) {
      frame_.uStack_a4 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 5));
      frame_.uStack_a4 = frame_.uStack_a4 >> 1;
      uVar18 = uRam80004358;
    }
    else if (iVar6 == 500) {
      frame_.uStack_a4 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
      frame_.uStack_a4 = frame_.uStack_a4 >> 1;
      uVar18 = uRam80004358;
    }
    else if (iVar6 == 1000) {
      iVar6 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
      uVar9 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 5));
      iVar14 = playback_viewport_get_pan_step((PlaybackViewport *)(uintptr_t)((int)param_1 + 0x3c));
      frame_.uStack_a4 = (iVar6 - (uVar9 >> 1)) + iVar14;
      uVar18 = uRam80004358;
    }
    else {
      uVar9 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
      uVar18 = compute_lens_fw_crc32(uVar9);
      uVar9 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 5));
      uVar17 = compute_lens_fw_crc32(uVar9);
      uVar9 = (uint)((ulonglong)uVar17 >> 0x20);
      lVar16 = multiply_two_floats(uVar9,(uint)uVar17,0x3fe00000,0);
      uVar19 = compare_64_bit_integers((uint)((ulonglong)uVar18 >> 0x20),(uint)uVar18,uVar9,(uint)uVar17);
      frame_.uStack_7c = (uint)((ulonglong)lVar16 >> 0x20);
      frame_.uStack_78 = (uint)lVar16;
      uVar20 = add_two_64_bit_integers(0x3fe00000,0x0,frame_.uStack_7c,frame_.uStack_78);
      lVar16 = multiply_two_floats((uint)(uVar19 >> 0x20),(uint)uVar19,(uint32_t)(uRam80004350 >> 32),
                            (uint32_t)uRam80004350);
      uVar19 = add_two_64_bit_integers((uint)((ulonglong)lVar16 >> 0x20),(uint)lVar16,(uint)(uVar20 >> 0x20),
                            (uint)uVar20);
      frame_.uStack_a4 = normalize_fixed_point_value_105448ac((uint)(uVar19 >> 0x20),(uint)uVar19);
      uVar18 = uRam80004358;
    }
    uRam80004358 = uVar18;
    lVar16 = multiply_two_floats((uint32_t)(uRam80004358 >> 32),(uint32_t)uRam80004358,0x408f4000,0);
    iVar6 = normalize_fixed_point_value_105448ac((uint)((ulonglong)lVar16 >> 0x20),(uint)lVar16);
    if (iVar6 == 0) {
      uVar9 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 5));
      uVar9 = uVar9 >> 1;
    }
    else if (iVar6 == 500) {
      uVar9 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_28.uStack_28);
      uVar9 = uVar9 >> 1;
    }
    else if (iVar6 == 1000) {
      iVar6 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_28.uStack_28);
      uVar9 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 5));
      iVar14 = playback_viewport_get_pan_step((PlaybackViewport *)(uintptr_t)((int)param_1 + 0x3c));
      uVar9 = (iVar6 - (uVar9 >> 1)) + iVar14;
    }
    else {
      uVar9 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_28.uStack_28);
      frame_.uStack_60 = compute_lens_fw_crc32(uVar9);
      uVar9 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_44 + 5));
      uVar18 = compute_lens_fw_crc32(uVar9);
      uVar9 = (uint)((ulonglong)uVar18 >> 0x20);
      lVar16 = multiply_two_floats(uVar9,(uint)uVar18,0x3fe00000,0);
      uVar19 = compare_64_bit_integers((uint)(((uint32_t)((uint64_t)(frame_.uStack_60) >> 32))),(uint)(((uint32_t)((uint64_t)(frame_.uStack_60) >> 0))),(uint)(uVar9),(uint)uVar18);
      frame_.uStack_68 = (uint)((ulonglong)lVar16 >> 0x20);
      frame_.uStack_64 = (uint)lVar16;
      uVar20 = add_two_64_bit_integers(0x3fe00000,0x0,frame_.uStack_68,frame_.uStack_64);
      frame_.uStack_70 = (uint)(uVar19 >> 0x20);
      frame_.uStack_6c = (uint)uVar19;
      lVar16 = multiply_two_floats(frame_.uStack_70,frame_.uStack_6c,(uint32_t)(uRam80004358 >> 32),(uint32_t)uRam80004358);
      uVar19 = add_two_64_bit_integers((uint)((ulonglong)lVar16 >> 0x20),(uint)lVar16,(uint)(uVar20 >> 0x20),
                            (uint)uVar20);
      uVar9 = normalize_fixed_point_value_105448ac((uint)(uVar19 >> 0x20),(uint)uVar19);
    }
    gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), frame_.uStack_a4, uVar9);
    iVar6 = 8;
    do {
      iVar14 = iVar6 + -4;
      *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6);
      iVar6 = iVar14;
    } while (iVar14 != 0);
    playback_viewport_set_center_rotated((PlaybackViewport *)(uintptr_t)((uint32_t *)((int)param_1 + 0x3c)),(uint32_t *)(frame_.auStack_58));
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
    gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), 2);
    gui_size_delete((GuiSize *)(void *)&_cfg_28.uStack_28, 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.auStack_44 + 5), 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.auStack_44 + 3), 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.auStack_44 + 1), 2);
    gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 3), 2);
    gui_size_delete((GuiSize *)(void *)puVar4, 2);
    uVar18 = uRam80004350;
    uVar17 = uRam80004358;
  }
  uRam80004358 = uVar17;
  uRam80004350 = uVar18;
  return;
}
