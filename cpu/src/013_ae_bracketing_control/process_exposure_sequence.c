/* @k10d process_exposure_sequence @ 0x10368aaa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * purpose:
 *   Iterates through a list of exposure steps, executing metering and sensor readout
 *   operations for each.
 * summary:
 *   The function retrieves a count from a sub-object at offset 0x1c and loops through that
 *   many entries. For each entry, it calls process_event_and_return_field_1036bc82 and
 *   dispatch_three_params_and_return_offset (likely metering/sensor control), updates state
 *   at offset 0x130, and performs a write operation via
 *   dispatch_event_with_payload_1036b92c with retry logic. It finishes by calling
 *   dispatch_three_params_and_return_offset with values from offsets 0x16/0x18 and updating
 *   the state via write_two_words_to_struct_10381f44. The structure suggests a multi-step
 *   exposure or metering sequence typical of DSLR AE/AF routines.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "gui_size.h"
#include "cluster_map.h"
#include "cluster_map2.h"
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x10368b6e) overlaps instruction at (ram,0x10368b6c)
    */

uint32_t process_exposure_sequence(void *param_1)

{
  int iVar1;
  cls_105aae94 *pcVar2;
  cls_10558e74 *pcVar3;
  char cVar10;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint16_t uVar8;
  uint32_t uVar7;
  byte bVar11;
  uint16_t uVar9;
  uint extraout_r4;
  int iVar12;
  uint uVar13;
  uint32_t *puVar14;
  /* stock frame offsets 0x84..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_84[5];
    uint8_t pad_0_[68];
    int iStack_2c;
    uint8_t pad_1_[12];
    cls_10558e74* pcStack_1c;
    uint8_t pad_2_[4];
    uint32_t uStack_14;
    uint8_t auStack_10[8];
  } frame_;
  uint32_t auStack_18[2];   /* a two-word pair: stock's next slot is its second word */
  puVar14 = (uint32_t *)frame_.auStack_84;
  iVar1 = (int)param_1 + 0x1c;
  cVar10 = read_byte_at_offset_four_1051e91e(iVar1);
  if (cVar10 != '\0') {
    frame_.iStack_2c = 1;
    iVar12 = 0;
    do {
      (((vtbl_entry*)(*(int *)(iVar12 + -0x7ffea0d4)))[2].fn)
                (((vtbl_entry*)(*(int *)(iVar12 + -0x7ffea0d4)))[2].adj + iVar12 + -0x7ffea0e8);
      (((vtbl_entry*)(*(int *)(iVar12 + -0x7ffe9ec0)))[2].fn)
                (((vtbl_entry*)(*(int *)(iVar12 + -0x7ffe9ec0)))[2].adj + iVar12 + -0x7ffe9ed4);
      (((vtbl_entry*)(*(int *)(iVar12 + -0x7ffe9cac)))[2].fn)
                (((vtbl_entry*)(*(int *)(iVar12 + -0x7ffe9cac)))[2].adj + iVar12 + -0x7ffe9cc0);
      iVar12 = iVar12 + 0x63c;
      frame_.iStack_2c = frame_.iStack_2c + -1;
    } while (-1 < frame_.iStack_2c);
    frame_.pcStack_1c = (cls_10558e74 *)((int)param_1 + 0x6c);
    register_menu_item_groups(frame_.pcStack_1c);
    init_struct_and_set_offset_field(param_1);
    cVar10 = read_byte_at_offset_four_1051e91e(iVar1);
    if (cVar10 != '\0') {
      uVar13 = 0;
      do {
        if (*(char *)((int)param_1 + 0x14) != '\0') {
          return 1;
        }
        *(uint *)((int)param_1 + 0x13c) = uVar13;
        pcVar2 = (cls_105aae94 *)((int)param_1 + 0x118);
        cluster_map2_clear((ClusterMap2 *)(uintptr_t)(pcVar2));
        iVar12 = (int)param_1 + 0x1c;
        uVar4 = read_pointer_from_table(iVar12,uVar13);
        iVar5 = process_event_and_return_field_1036bc82(param_1,uVar4,pcVar2);
        if (iVar5 != 1) {
          return 0;
        }
        uVar4 = cluster_map_find_first((ClusterMap *)(uintptr_t)((int *)pcVar2));
        *(short *)((int)param_1 + uVar13 * 2 + 0x130) = (short)uVar4;
        uVar4 = read_pointer_from_table(iVar12,uVar13);
        iVar5 = dispatch_three_params_and_return_offset(param_1,uVar4,(uint)*(ushort *)((int)param_1 + uVar13 * 2 + 0x130));
        if (iVar5 != 1) {
          return 0;
        }
        pcVar3 = (cls_10558e74 *)((int)param_1 + 0x6c);
        transform_and_copy_six_words((int)(frame_.auStack_10), (int)(pcVar3));
        iVar5 = 8;
        do {
          iVar5 = iVar5 + -4;
          *(uint32_t *)((uint8_t *)auStack_18 + iVar5) = *(uint32_t *)(frame_.auStack_10 + iVar5);
        } while (iVar5 != 0);
        iVar5 = uVar13 * 0x214;
        *puVar14 = 0;
        puVar14[1] = 0;
        puVar14[2] = 0xffffffff;
        puVar14[3] = 3;
        *(uint8_t *)((int)puVar14 + 0x13) = DAT_800043a0/*SDRAM*/;
        iVar6 = dispatch_event_with_payload_1036b92c(param_1,1,auStack_18,iVar5 + -0x7ffea0e8,*puVar14,puVar14[1],puVar14[2]
                             ,puVar14[3],*(uint8_t *)((int)puVar14 + 0x13));
        if (iVar6 == 1) {
code_r0x10368cf4:
          build_and_send_param_record((void *)param_1);
        }
        else {
          (((vtbl_entry*)(*(int *)(iVar5 + -0x7ffea0d4)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar5 + -0x7ffea0d4)))[2].adj + iVar5 + -0x7ffea0e8);
          *puVar14 = 0;
          puVar14[1] = 0;
          puVar14[2] = 0xffffffff;
          puVar14[3] = 3;
          *(uint8_t *)((int)puVar14 + 0x13) = DAT_800043a0/*SDRAM*/;
          iVar6 = dispatch_event_with_payload_1036b92c(param_1,2,auStack_18,iVar5 + -0x7ffea0e8,*puVar14,puVar14[1],
                               puVar14[2],puVar14[3],*(uint8_t *)((int)puVar14 + 0x13));
          if (iVar6 == 1) goto code_r0x10368cf4;
          (((vtbl_entry*)(*(int *)(iVar5 + -0x7ffea0d4)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar5 + -0x7ffea0d4)))[2].adj + iVar5 + -0x7ffea0e8);
          register_menu_item_and_clear_flag_10381da2(pcVar3,*(int *)((int)param_1 + 0x13c));
        }
        iVar5 = *(int *)((int)param_1 + 0x13c);
        uVar8 = read_pointer_from_table(iVar12,uVar13);
        write_word_and_notify((int)pcVar3,iVar5,uVar8);
        uVar4 = *(uint32_t *)((int)param_1 + 0x13c);
        uVar7 = call_function_from_table(iVar12,uVar13);
        FUN_10381eea((int)(pcVar3), (int)(uVar4), (int)(uVar7));
        ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)pcVar3);
        gui_size_delete((GuiSize *)(void *)auStack_18, 2);
        uVar13 = uVar13 + 1 & 0xff;
        bVar11 = read_byte_at_offset_four_1051e91e(iVar12);
      } while (uVar13 < bVar11);
    }
    cVar10 = read_byte_at_offset_four_1051e91e(iVar1);
    uVar13 = 0;
    if (cVar10 != '\0') {
      do {
        invoke_virtual_slot_one_10381e04((cls_10558e74 *)((int)param_1 + 0x6c),uVar13);
        uVar13 = uVar13 + 1 & 0xff;
        bVar11 = read_byte_at_offset_four_1051e91e((int)param_1 + 0x1c);
      } while (uVar13 < bVar11);
    }
    iVar1 = dispatch_three_params_and_return_offset(param_1,(uint)*(ushort *)((int)param_1 + 0x16),
                         (uint)*(ushort *)((int)param_1 + 0x18));
    if (iVar1 == 1) {
      iVar1 = (int)param_1 + 0x1c;
      uVar8 = read_offset_six_word_1051e92a(iVar1);
      uVar9 = read_offset_8_field(iVar1);
      write_two_words_to_struct_10381f44(frame_.pcStack_1c,uVar8,uVar9);
      bVar11 = read_byte_at_offset_five_1051e924(iVar1);
      extraout_r4 = (uint)bVar11;
      register_menu_item_with_label_10381f4e(frame_.pcStack_1c,extraout_r4);
      uVar8 = read_pointer_from_table(iVar1,extraout_r4);
      *(uint16_t *)((int)param_1 + 0x16) = uVar8;
      *(uint16_t *)((int)param_1 + 0x18) = *(uint16_t *)((int)param_1 + extraout_r4 * 2 + 0x130)
      ;
      init_struct_and_set_offset_field(param_1);
      bVar11 = read_byte_at_offset_four_1051e91e(iVar1);
      uVar13 = read_byte_at_offset_one_1051e90c(iVar1);
      if (bVar11 != uVar13) {
        check_kernel_call_success_10459fea(0x64);
      }
      return 1;
    }
  }
  return 0;
}
