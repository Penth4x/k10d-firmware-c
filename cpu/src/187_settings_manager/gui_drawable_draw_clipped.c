/* @k10d gui_drawable_draw_clipped @ 0x1048c506
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Applies a bitwise mask to pixel data in a buffer based on a flag in the object.
 * summary:
 *   The function initializes an object structure and then processes a data buffer (likely a
 *   Bayer image) by applying a bitwise mask. It uses a flag at offset 0x18 to select
 *   between shifting pixels right by 1 (clearing LSB) or masking with
 *   0x44444444/0x11111111. It iterates through rows of the buffer, applying the mask to
 *   each pixel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_triple_buffer.h"

/* WARNING: Instruction at (ram,0x1048c606) overlaps instruction at (ram,0x1048c604)
    */

void gui_drawable_draw_clipped(int param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  void *pvVar5;
  uint64_t d_tmp;
  int *piVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint64_t uVar11;
  /* stock frame offsets 0x88..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint uStack_88;
    uint uStack_84;
    uint uStack_80;
    uint8_t pad_0_[16];
    int aiStack_6c[13];
    uint32_t auStack_38[2];
    uint32_t auStack_30[2];
    uint32_t auStack_28[4];
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  frame_.aiStack_6c[0] = param_2;
  uVar3 = osd_tb_select_channel((OsdTripleBuffer *)(void *)(*(uint32_t *)(param_1 + 0x1c)));
  *(uint32_t *)(param_1 + 4) = uVar3;
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  iVar2 = *(int *)(param_1 + 0x1c);
  iVar8 = 8;
  do {
    iVar10 = iVar8 + -4;
    *(uint32_t *)((int)frame_.aiStack_6c + iVar8 + 8) = *(uint32_t *)(iVar10 + iVar2 + 0x10);
    iVar8 = iVar10;
  } while (iVar10 != 0);
  iVar8 = 8;
  do {
    iVar2 = iVar8 + -4;
    *(uint32_t *)((int)frame_.aiStack_6c + iVar8) = *(uint32_t *)((int)frame_.aiStack_6c + iVar8 + 8);
    iVar8 = iVar2;
  } while (iVar2 != 0);
  piVar6 = frame_.aiStack_6c + 1;
  uVar3 = return_first_word_1045c514(piVar6);
  *(short *)(param_1 + 0x14) = (short)uVar3;
  free_heap_if_flagged_1045c402(piVar6,2);
  iVar2 = *(int *)(param_1 + 0x1c);
  iVar8 = 8;
  do {
    iVar10 = iVar8 + -4;
    *(uint32_t *)((int)frame_.aiStack_6c + iVar8 + 8) = *(uint32_t *)(iVar10 + iVar2 + 0x10);
    iVar8 = iVar10;
  } while (iVar10 != 0);
  iVar8 = 8;
  do {
    iVar2 = iVar8 + -4;
    *(uint32_t *)((int)frame_.aiStack_6c + iVar8) = *(uint32_t *)((int)frame_.aiStack_6c + iVar8 + 8);
    iVar8 = iVar2;
  } while (iVar2 != 0);
  uVar3 = read_struct_field_at_offset_4(piVar6);
  *(short *)(param_1 + 0x16) = (short)uVar3;
  free_heap_if_flagged_1045c402(piVar6,2);
  iVar8 = *(int *)(*(int *)(param_1 + 0x1c) + 0x18);
  uVar3 = (((vtbl_entry*)(iVar8))[4].fn)(*(int *)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar8))[4].adj);
  gui_drawable_set_visible(param_1,uVar3);
  (((vtbl_entry*)(*(int *)(param_1 + 0x20)))[2].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x20)))[2].adj + param_1);
  if (frame_.aiStack_6c[0] == 0) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x20)))[3].fn)
              (frame_.aiStack_6c + 9,((vtbl_entry*)(*(int *)(param_1 + 0x20)))[3].adj + param_1);
    iVar8 = 0x10;
    do {
      iVar2 = iVar8 + -4;
      *(uint32_t *)((int)frame_.aiStack_6c + iVar8 + 0x10) =
           *(uint32_t *)((int)frame_.aiStack_6c + iVar8 + 0x20);
      iVar8 = iVar2;
    } while (iVar2 != 0);
    piVar6 = frame_.aiStack_6c + 5;
    if (*(char *)(param_1 + 0x18) == '\0') {
      iVar8 = call_single_helper_1045c0f2(piVar6);
      iVar10 = *(int *)(param_1 + 4);
      iVar2 = call_single_helper_with_param_1045c10e((int)piVar6);
      iVar8 = iVar10 + iVar8 + iVar2 * (uint)*(ushort *)(param_1 + 0x14);
      frame_.uStack_80 = 0;
      iVar2 = increment_callee_result_1045c1de(piVar6);
      if (iVar2 != 0) {
        do {
          iVar2 = increment_callee_result_1045c1c4((int)(frame_.aiStack_6c + 5));
          uVar4 = 0;
          if (iVar2 != 0) {
            do {
              *(char *)(uVar4 + iVar8) = (char)((int)(uint)*(byte *)(uVar4 + iVar8) >> 1);
              uVar4 = uVar4 + 1;
              uVar7 = increment_callee_result_1045c1c4((int)(frame_.aiStack_6c + 5));
            } while (uVar4 < uVar7);
          }
          iVar8 = (uint)*(ushort *)(param_1 + 0x14) + iVar8;
          frame_.uStack_80 = frame_.uStack_80 + 1;
          uVar4 = increment_callee_result_1045c1de(frame_.aiStack_6c + 5);
        } while (frame_.uStack_80 < uVar4);
      }
    }
    else {
      uVar4 = call_single_helper_1045c0f2(piVar6);
      iVar8 = uVar4 - (uVar4 & 0xfffffff8);
      if (iVar8 != 0) {
        forward_two_args_to_helper_1045c0e4(piVar6,uVar4 - iVar8);
        iVar2 = read_field_at_offset_8_1045c1b4((int)piVar6);
        uVar3 = call_helper_with_offset_pointer_1045c1ce((int)piVar6);
        pvVar5 = (void *)alloc_two_word_pair_1045c3dc(frame_.auStack_38,iVar2 + iVar8,uVar3);
        copy_four_words(piVar6,pvVar5);
        free_heap_if_flagged_1045c402(frame_.auStack_38,2);
      }
      uVar4 = read_field_at_offset_8_1045c1b4((int)piVar6);
      if (uVar4 == (uVar4 & 0xfffffff8)) {
        iVar8 = read_field_at_offset_8_1045c1b4((int)piVar6);
      }
      else {
        iVar8 = read_field_at_offset_8_1045c1b4((int)piVar6);
        uVar4 = read_field_at_offset_8_1045c1b4((int)piVar6);
        iVar8 = iVar8 + 8 + ((uVar4 & 0xfffffff8) - uVar4);
      }
      uVar3 = call_helper_with_offset_pointer_1045c1ce((int)piVar6);
      pvVar5 = (void *)alloc_two_word_pair_1045c3dc(frame_.auStack_30,iVar8,uVar3);
      copy_four_words(piVar6,pvVar5);
      free_heap_if_flagged_1045c402(frame_.auStack_30,2);
      uVar1 = *(ushort *)(param_1 + 0x14);
      uVar11 = abs_uint32(*(uint16_t *)(param_1 + 0x16));
      d_tmp = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar11 >> 0x20),(uint)uVar11,0x3ff80000,0);
      iVar8 = normalize_fixed_point_value_105448ac((uint)(d_tmp >> 32),(uint)d_tmp);
      iVar9 = *(int *)(param_1 + 4);
      iVar2 = call_single_helper_1045c0f2(piVar6);
      iVar10 = call_single_helper_with_param_1045c10e((int)piVar6);
      iVar2 = (uint)uVar1 * iVar8 + iVar9 + iVar2 / 2 +
              iVar10 * ((int)(uint)*(ushort *)(param_1 + 0x14) >> 1);
      frame_.uStack_84 = 0;
      iVar8 = increment_callee_result_1045c1de(piVar6);
      if (iVar8 != 0) {
        do {
          uVar4 = increment_callee_result_1045c1c4((int)(frame_.aiStack_6c + 5));
          uVar7 = 0;
          if (uVar4 >> 3 != 0) {
            iVar8 = 0;
            do {
              *(uint *)(iVar8 + iVar2) = *(uint *)(iVar8 + iVar2) & 0x44444444;
              uVar7 = uVar7 + 1;
              uVar4 = increment_callee_result_1045c1c4((int)(frame_.aiStack_6c + 5));
              iVar8 = iVar8 + 4;
            } while (uVar7 < uVar4 >> 3);
          }
          iVar2 = ((int)(uint)*(ushort *)(param_1 + 0x14) >> 3) * 4 + iVar2;
          frame_.uStack_84 = frame_.uStack_84 + 1;
          uVar4 = increment_callee_result_1045c1de(frame_.aiStack_6c + 5);
        } while (frame_.uStack_84 < uVar4);
      }
    }
    destroy_text_widget(frame_.aiStack_6c + 5,2);
  }
  if (*(char *)(param_1 + 0x19) != '\0') {
    (((vtbl_entry*)(*(int *)(param_1 + 0x20)))[3].fn)
              (frame_.auStack_28,((vtbl_entry*)(*(int *)(param_1 + 0x20)))[3].adj + param_1);
    uVar4 = call_single_helper_1045c0f2(frame_.auStack_28);
    iVar8 = uVar4 - (uVar4 & 0xfffffff8);
    if (iVar8 != 0) {
      forward_two_args_to_helper_1045c0e4(frame_.auStack_28,uVar4 - iVar8);
      iVar2 = read_field_at_offset_8_1045c1b4((int)frame_.auStack_28);
      uVar3 = call_helper_with_offset_pointer_1045c1ce((int)frame_.auStack_28);
      pvVar5 = (void *)alloc_two_word_pair_1045c3dc(frame_.auStack_18,iVar2 + iVar8,uVar3);
      copy_four_words(frame_.auStack_28,pvVar5);
      free_heap_if_flagged_1045c402(frame_.auStack_18,2);
    }
    uVar4 = read_field_at_offset_8_1045c1b4((int)frame_.auStack_28);
    if (uVar4 == (uVar4 & 0xfffffff8)) {
      iVar8 = read_field_at_offset_8_1045c1b4((int)frame_.auStack_28);
    }
    else {
      iVar8 = read_field_at_offset_8_1045c1b4((int)frame_.auStack_28);
      uVar4 = read_field_at_offset_8_1045c1b4((int)frame_.auStack_28);
      iVar8 = iVar8 + 8 + ((uVar4 & 0xfffffff8) - uVar4);
    }
    uVar3 = call_helper_with_offset_pointer_1045c1ce((int)frame_.auStack_28);
    pvVar5 = (void *)alloc_two_word_pair_1045c3dc(frame_.auStack_10,iVar8,uVar3);
    copy_four_words(frame_.auStack_28,pvVar5);
    free_heap_if_flagged_1045c402(frame_.auStack_10,2);
    uVar1 = *(ushort *)(param_1 + 0x14);
    uVar11 = abs_uint32(*(uint16_t *)(param_1 + 0x16));
    d_tmp = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar11 >> 0x20),(uint)uVar11,0x3ff80000,0);
    iVar8 = normalize_fixed_point_value_105448ac((uint)(d_tmp >> 32),(uint)d_tmp);
    iVar9 = *(int *)(param_1 + 4);
    iVar2 = call_single_helper_1045c0f2(frame_.auStack_28);
    iVar10 = call_single_helper_with_param_1045c10e((int)frame_.auStack_28);
    iVar2 = (uint)uVar1 * iVar8 + iVar9 + iVar2 / 2 +
            iVar10 * ((int)(uint)*(ushort *)(param_1 + 0x14) >> 1);
    frame_.uStack_88 = 0;
    iVar8 = increment_callee_result_1045c1de(frame_.auStack_28);
    if (iVar8 != 0) {
      do {
        uVar4 = increment_callee_result_1045c1c4((int)frame_.auStack_28);
        uVar7 = 0;
        if (uVar4 >> 3 != 0) {
          iVar8 = 0;
          do {
            *(uint *)(iVar8 + iVar2) = *(uint *)(iVar8 + iVar2) | 0x11111111;
            uVar7 = uVar7 + 1;
            uVar4 = increment_callee_result_1045c1c4((int)frame_.auStack_28);
            iVar8 = iVar8 + 4;
          } while (uVar7 < uVar4 >> 3);
        }
        iVar2 = ((int)(uint)*(ushort *)(param_1 + 0x14) >> 3) * 4 + iVar2;
        frame_.uStack_88 = frame_.uStack_88 + 1;
        uVar4 = increment_callee_result_1045c1de(frame_.auStack_28);
      } while (frame_.uStack_88 < uVar4);
    }
    destroy_text_widget(frame_.auStack_28,2);
  }
  return;
}
