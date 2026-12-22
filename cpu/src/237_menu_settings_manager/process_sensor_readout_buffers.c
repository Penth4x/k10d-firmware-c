/* @k10d process_sensor_readout_buffers @ 0x104cd5d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 237_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and processes up to four sensor data buffers based on a mode bitmask, writing
 *   results to output pointers.
 * summary:
 *   The function allocates four 1KB heap buffers and determines dimensions (width/height)
 *   from a source object. It checks a 4-bit mode mask at param_1+0x1fc to selectively
 *   process up to four data streams. For each enabled stream, it calls a processing routine
 *   (build_exposure_param_block) and stores the result pointer in the corresponding output
 *   slot (param_1+0x200..0x20c). If processing fails, it zeroes the output buffers.
 *   Finally, it sets a status code at param_1+0x214 and frees the temporary buffers.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "aligned_pool_buf.h"
#include "sensor_pipeline_ops.h"
#include "sensor_pipe_cmd_ops.h"

void process_sensor_readout_buffers(int param_1)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint32_t uVar3;
  cls_105b934c *pcVar4;
  cls_105b934c *pcVar5;
  cls_105b934c *pcVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  int *piVar10;
  uint uVar11;
  uint uVar12;
  uint64_t d1, d2, d3, d4;
  int iVar13;
  uint32_t *puVar14;
  int iVar15;
  int iVar16;
  int *piVar17;
  uint64_t uVar18;
  /* stock frame offsets 0x3b4..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3b4[3];
    uint8_t pad_0_[28];
    uint uStack_38c;
    uint uStack_388;
    uint8_t pad_1_[116];
    uint32_t auStack_310[3];
    uint8_t pad_2_[755];
    uint8_t uStack_11;
    ushort auStack_10[4];
  } frame_;
  struct {   /* stock frame layout: SP-0x304 .. SP-0x14 (0x2f0 bytes) */
    cls_105b9458 cStack_304;  /* +0x00 */
    uint32_t auStack_f0[2];  /* +0x214 */
    uint8_t auStack_e8[8];  /* +0x21c */
    uint32_t auStack_e0[22];  /* +0x224 */
    uint32_t auStack_88[22];  /* +0x27c */
    uint32_t auStack_30[7];  /* +0x2d4 */
  
  uint8_t tail_[3];
} _cfg_304;
  piVar17 = (int *)frame_.auStack_3b4;
  piVar7 = (int *)heap_alloc_2(0x400);
  piVar8 = (int *)heap_alloc_2(0x400);
  piVar9 = (int *)heap_alloc_2(0x400);
  piVar10 = (int *)heap_alloc_2(0x400);
  frame_.auStack_10[0] = 0;
  frame_.auStack_10[1] = 0;
  frame_.auStack_10[2] = 0;
  frame_.auStack_10[3] = 0;
  copy_two_words_from_param2((int)_cfg_304.auStack_e8,*(int *)(param_1 + 0x1f8));
  iVar13 = 8;
  do {
    iVar15 = iVar13 + -4;
    *(uint32_t *)((int)frame_.auStack_310 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
    iVar13 = iVar15;
  } while (iVar15 != 0);
  puVar14 = frame_.auStack_310 + 1;
  uVar11 = gui_size_get_width((const GuiSize *)(const void *)puVar14);
  gui_size_delete((GuiSize *)(void *)puVar14, 2);
  copy_two_words_from_param2((int)_cfg_304.auStack_e8,*(int *)(param_1 + 0x1f8));
  iVar13 = 8;
  do {
    iVar15 = iVar13 + -4;
    *(uint32_t *)((int)frame_.auStack_310 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
    iVar13 = iVar15;
  } while (iVar15 != 0);
  uVar12 = gui_size_get_height((const GuiSize *)(const void *)puVar14);
  gui_size_delete((GuiSize *)(void *)puVar14, 2);
  if ((uVar11 < 0x281) || (uVar12 < 0x1e1)) {
    frame_.uStack_38c = ((uVar11 >> 5) - 1) * 0x20;
    d1 = compute_lens_fw_crc32(uVar11);
    d2 = compute_lens_fw_crc32(uVar12);
    d3 = compute_lens_fw_crc32(frame_.uStack_38c);
    uVar18 = multiply_fixed_point_values_105445a2((uint)(d2 >> 32),(uint)d2,(uint)(d1 >> 32),(uint)d1);
    d4 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar18 >> 0x20),(uint)uVar18,(uint)(d3 >> 32),(uint)d3);
    frame_.uStack_388 = normalize_fixed_point_value_105448ac((uint)(d4 >> 32),(uint)d4);
    frame_.uStack_388 = frame_.uStack_388 & 0xfffe;
  }
  else {
    playback_viewport_new((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0));
    *(short *)((int)piVar17 + 2) = (short)uVar12;
    *(uint16_t *)((int)piVar17 + 6) = 100;
    playback_viewport_init((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0),0x280,0x1e0,uVar11 & 0xffff,*(uint16_t *)((int)piVar17 + 2),
                 *(uint16_t *)((int)piVar17 + 6));
    playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0),5);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_304.auStack_e8),(PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0));
    iVar13 = 8;
    do {
      iVar15 = iVar13 + -4;
      *(uint32_t *)((int)_cfg_304.auStack_88 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
      iVar13 = iVar15;
    } while (iVar15 != 0);
    puVar14 = _cfg_304.auStack_88 + 1;
    frame_.uStack_38c = gui_size_get_width((const GuiSize *)(const void *)puVar14);
    gui_size_delete((GuiSize *)(void *)puVar14, 2);
    playback_viewport_get_view_dim((void *)(uintptr_t)(_cfg_304.auStack_e8),(PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0));
    iVar13 = 8;
    do {
      iVar15 = iVar13 + -4;
      *(uint32_t *)((int)_cfg_304.auStack_88 + iVar13) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar13);
      iVar13 = iVar15;
    } while (iVar15 != 0);
    frame_.uStack_388 = gui_size_get_height((const GuiSize *)(const void *)puVar14);
    gui_size_delete((GuiSize *)(void *)puVar14, 2);
    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(_cfg_304.auStack_e0),2);
  }
  cls_105b9458_new(&_cfg_304.cStack_304);
  gui_size_new((GuiSize *)(void *)(uintptr_t)(&_cfg_304.auStack_f0[0]), frame_.uStack_38c, frame_.uStack_388);
  iVar13 = sp_process_two_point_event(param_1,&_cfg_304.auStack_f0[0],*(uint8_t **)(param_1 + 0x1f8),&_cfg_304.cStack_304);
  if (iVar13 != 0) {
    if (((*(uint *)(param_1 + 0x1fc) & 1) != 0) && (*(int *)(param_1 + 0x200) != 0)) {
      uVar3 = *(uint32_t *)(param_1 + 0x4c);
      copy_two_words_from_param2((int)_cfg_304.auStack_e8,(int)&_cfg_304.cStack_304);
      iVar15 = 8;
      do {
        iVar16 = iVar15 + -4;
        *(uint32_t *)((int)_cfg_304.auStack_88 + iVar15 + 8) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar15);
        iVar15 = iVar16;
      } while (iVar16 != 0);
      *piVar17 = (int)&frame_.auStack_10[0];
      build_exposure_param_block(uVar3,_cfg_304.cStack_304.field_0x20,_cfg_304.auStack_88 + 3,piVar7,(uint16_t *)*piVar17);
      gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_88 + 3), 2);
      uVar11 = piVar7[frame_.auStack_10[0]];
      puVar14 = *(uint32_t **)(param_1 + 0x200);
      uVar1 = *(uint16_t *)(puVar14 + 1);
      uVar2 = *(uint16_t *)((int)puVar14 + 6);
      *piVar17 = *puVar14;
      *(uint16_t *)((int)piVar17 + 6) = uVar1;
      *(uint16_t *)((int)piVar17 + 10) = uVar2;
      resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar7,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                   *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
    }
    if ((*(uint *)(param_1 + 0x1fc) & 0xe) != 0) {
      pcVar4 = (cls_105b934c *)(_cfg_304.auStack_88 + 5);
      aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar4));
      pcVar5 = (cls_105b934c *)(_cfg_304.auStack_88 + 0xb);
      aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar5));
      pcVar6 = (cls_105b934c *)(_cfg_304.auStack_88 + 0x11);
      aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar6));
      *piVar17 = (int)pcVar6;
      iVar13 = sp_compute_three_channel_metric(param_1,(int)&_cfg_304.cStack_304,(int *)pcVar4,(int *)pcVar5,(int *)*piVar17);
      if (iVar13 != 0) {
        uVar11 = 0;
        if (((*(uint *)(param_1 + 0x1fc) & 2) != 0) && (*(int *)(param_1 + 0x204) != 0)) {
          uVar3 = *(uint32_t *)(param_1 + 0x4c);
          uVar12 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar4));
          copy_two_words_from_param2((int)_cfg_304.auStack_e8,(int)&_cfg_304.cStack_304);
          iVar15 = 8;
          do {
            iVar16 = iVar15 + -4;
            *(uint32_t *)((int)_cfg_304.auStack_30 + iVar15) = *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar15);
            iVar15 = iVar16;
          } while (iVar16 != 0);
          *piVar17 = (int)&frame_.auStack_10[1];
          build_exposure_param_block(uVar3,uVar12,_cfg_304.auStack_30 + 1,piVar8,(uint16_t *)*piVar17);
          gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_30 + 1), 2);
          if (piVar8[frame_.auStack_10[1]] != 0) {
            uVar11 = piVar8[frame_.auStack_10[1]];
          }
        }
        if (((*(uint *)(param_1 + 0x1fc) & 4) != 0) && (*(int *)(param_1 + 0x208) != 0)) {
          uVar3 = *(uint32_t *)(param_1 + 0x4c);
          uVar12 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar5));
          copy_two_words_from_param2((int)_cfg_304.auStack_e8,(int)&_cfg_304.cStack_304);
          iVar15 = 8;
          do {
            iVar16 = iVar15 + -4;
            *(uint32_t *)((int)_cfg_304.auStack_30 + iVar15 + 8) =
                 *(uint32_t *)((int)&_cfg_304.auStack_f0[1] + iVar15);
            iVar15 = iVar16;
          } while (iVar16 != 0);
          *piVar17 = (int)&frame_.auStack_10[2];
          build_exposure_param_block(uVar3,uVar12,_cfg_304.auStack_30 + 3,piVar9,(uint16_t *)*piVar17);
          gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_30 + 3), 2);
          if (uVar11 < (uint)piVar9[frame_.auStack_10[2]]) {
            uVar11 = piVar9[frame_.auStack_10[2]];
          }
        }
        if (((*(uint *)(param_1 + 0x1fc) & 8) != 0) && (*(int *)(param_1 + 0x20c) != 0)) {
          frame_.auStack_310[0] = *(uint32_t *)(param_1 + 0x4c);
          uVar12 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar6));
          copy_two_words_from_param2((int)(_cfg_304.auStack_30 + 5),(int)&_cfg_304.cStack_304);
          *piVar17 = (int)&frame_.auStack_10[3];
          build_exposure_param_block(frame_.auStack_310[0],uVar12,_cfg_304.auStack_30 + 5,piVar10,(uint16_t *)*piVar17);
          gui_size_delete((GuiSize *)(void *)(uintptr_t)(_cfg_304.auStack_30 + 5), 2);
          if (uVar11 < (uint)piVar10[frame_.auStack_10[3]]) {
            uVar11 = piVar10[frame_.auStack_10[3]];
          }
        }
        if (((*(uint *)(param_1 + 0x1fc) & 2) != 0) &&
           (puVar14 = *(uint32_t **)(param_1 + 0x204), puVar14 != (uint32_t *)0x0)) {
          uVar1 = *(uint16_t *)(puVar14 + 1);
          uVar2 = *(uint16_t *)((int)puVar14 + 6);
          *piVar17 = *puVar14;
          *(uint16_t *)((int)piVar17 + 6) = uVar1;
          *(uint16_t *)((int)piVar17 + 10) = uVar2;
          resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar8,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                       *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
        }
        if (((*(uint *)(param_1 + 0x1fc) & 4) != 0) &&
           (puVar14 = *(uint32_t **)(param_1 + 0x208), puVar14 != (uint32_t *)0x0)) {
          uVar1 = *(uint16_t *)(puVar14 + 1);
          uVar2 = *(uint16_t *)((int)puVar14 + 6);
          *piVar17 = *puVar14;
          *(uint16_t *)((int)piVar17 + 6) = uVar1;
          *(uint16_t *)((int)piVar17 + 10) = uVar2;
          resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar9,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                       *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
        }
        if (((*(uint *)(param_1 + 0x1fc) & 8) != 0) &&
           (puVar14 = *(uint32_t **)(param_1 + 0x20c), puVar14 != (uint32_t *)0x0)) {
          uVar1 = *(uint16_t *)(puVar14 + 1);
          uVar2 = *(uint16_t *)((int)puVar14 + 6);
          *piVar17 = *puVar14;
          *(uint16_t *)((int)piVar17 + 6) = uVar1;
          *(uint16_t *)((int)piVar17 + 10) = uVar2;
          resample_histogram_to_bars_1052c3a4(&frame_.uStack_11,piVar10,uVar11,frame_.uStack_38c * frame_.uStack_388,(uint8_t *)*piVar17,
                       *(ushort *)((int)piVar17 + 6),*(ushort *)((int)piVar17 + 10));
        }
      }
      aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar6),2);
      aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar5),2);
      aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar4),2);
    }
  }
  heap_free_2((void *)piVar7);
  heap_free_2((void *)piVar8);
  heap_free_2((void *)piVar9);
  heap_free_2((void *)piVar10);
  if (iVar13 == 0) {
    if ((((*(uint *)(param_1 + 0x1fc) & 1) != 0) &&
        (piVar7 = *(int **)(param_1 + 0x200), piVar7 != (int *)0x0)) &&
       (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
      do {
        *(uint8_t *)(*piVar7 + iVar13) = 0;
        piVar7 = *(int **)(param_1 + 0x200);
        iVar13 = iVar13 + 1;
      } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
    }
    if ((*(uint *)(param_1 + 0x1fc) & 0xe) != 0) {
      if ((((*(uint *)(param_1 + 0x1fc) & 2) != 0) &&
          (piVar7 = *(int **)(param_1 + 0x204), piVar7 != (int *)0x0)) &&
         (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
        do {
          *(uint8_t *)(*piVar7 + iVar13) = 0;
          piVar7 = *(int **)(param_1 + 0x204);
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
      }
      if ((((*(uint *)(param_1 + 0x1fc) & 4) != 0) &&
          (piVar7 = *(int **)(param_1 + 0x208), piVar7 != (int *)0x0)) &&
         (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
        do {
          *(uint8_t *)(*piVar7 + iVar13) = 0;
          piVar7 = *(int **)(param_1 + 0x208);
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
      }
      if ((((*(uint *)(param_1 + 0x1fc) & 8) != 0) &&
          (piVar7 = *(int **)(param_1 + 0x20c), piVar7 != (int *)0x0)) &&
         (iVar13 = 0, *(short *)((int)piVar7 + 6) != 0)) {
        do {
          *(uint8_t *)(*piVar7 + iVar13) = 0;
          piVar7 = *(int **)(param_1 + 0x20c);
          iVar13 = iVar13 + 1;
        } while (iVar13 < (int)(uint)*(ushort *)((int)piVar7 + 6));
      }
    }
    if (*(char *)(param_1 + 0x219) == '\0') {
      *(uint32_t *)(param_1 + 0x214) = 0;
    }
    else {
      *(uint32_t *)(param_1 + 0x214) = 3;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x214) = 1;
  }
  *(uint32_t *)(param_1 + 0x210) = 0xc0017;
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(&_cfg_304.auStack_f0[0]), 2);
  cls_105b9458_delete(&_cfg_304.cStack_304,2);
  return;
}
