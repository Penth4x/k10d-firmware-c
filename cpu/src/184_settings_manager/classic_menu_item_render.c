/* @k10d classic_menu_item_render @ 0x10488b1e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_mode_code_action)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches an action based on a mode code read from param_1[0x11] and updates state via
 *   helper calls.
 * summary:
 *   The function reads a mode code from param_1[0x11] and branches on values 3 through 7.
 *   For each branch, it calls svc_screen_clear_osd and then specific helpers
 *   like release_aging_screen_get_instance, lens_com_check_screen_get_instance, or af_pint_disp_screen_get_instance.
 *   It also calls svc_screen_draw_text repeatedly with various parameters, likely
 *   to update display or state registers. The function concludes by calling
 *   clear_flag_at_offset_0x4c_10488f62 and clear_byte_at_offset_0x4d_10488f82 and returning
 *   a pointer stored in puStack_68.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "release_aging_screen.h"
#include "svc_screen_base.h"
#include "af_pint_disp_screen.h"
#include "lens_com_check_screen.h"
#include "service_ctrl.h"

uint32_t *
classic_menu_item_render(uint32_t *param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  uint16_t uVar1;
  uint uVar2;
  int iVar3;
  char cVar5;
  char cVar6;
  void *pvVar4;
  bool bVar7;
  void *puVar8;
  uint uVar9;
  uint8_t *puVar10;
  uint16_t *puVar10_h;
  /* stock frame offsets 0x90..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_90[3];
    uint8_t pad_0_[24];
    int iStack_6c;
    uint32_t* puStack_68;
    uint8_t pad_1_[8];
    uint8_t auStack_5c[83];
    uint8_t uStack_9;
  } frame_;
  puVar10 = (uint8_t *)frame_.auStack_90;
  puVar10_h = (uint16_t *)frame_.auStack_90;
  uVar2 = param_1[0x11];
  cVar5 = read_byte_at_offset_0x4d_10488f7c(param_1);
  cVar6 = get_select_flag(param_1);
  heap_alloc_one_byte_1045926e((int)&frame_.uStack_9);
  frame_.puStack_68 = param_1;
  if (cVar6 == '\0') {
    if ((cVar5 != '\0') && (uVar2 == 3)) {
      *(bool *)((int)param_1 + 0x4e) = *(char *)((int)param_1 + 0x4e) == '\0';
    }
  }
  else {
    if (uVar2 == 3) {
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
      iVar3 = (int)(uintptr_t)release_aging_screen_get_instance();
      *(uint *)(iVar3 + 0x6c) = (uint)(*(char *)((int)param_1 + 0x4e) != '\0');
      frame_.puStack_68 = (uint32_t *)release_aging_screen_get_instance();
    }
    else if (uVar2 == 4) {
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
       frame_.puStack_68 = (uint32_t *)lens_com_check_screen_get_instance();
    }
    else {
      if (uVar2 != 5) {
        if (uVar2 == 6) {
          svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
          pvVar4 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
          format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b3514/*ROM*/,pvVar4,param_4);
          iVar3 = svc_dsp_adj_dat_save_to_sd((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
          if (iVar3 == 0) {
            puVar8 = &DAT_105b3530/*ROM*/;
          }
          else {
            puVar8 = &DAT_105b3524/*ROM*/;
          }
        }
        else {
          if (uVar2 != 7) goto LAB_10488ce2;
          svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
          pvVar4 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
          format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b353c/*ROM*/,pvVar4,param_4);
          bVar7 = svc_dsp_adj_dat_load_from_sd((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
          if (bVar7) {
            puVar8 = &DAT_105b354c/*ROM*/;
          }
          else {
            puVar8 = &DAT_105b3558/*ROM*/;
          }
        }
        puVar10_h[1] = 0xb;
        puVar10_h[3] = 0xff;
        puVar10[0xb] = 0;
        svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,puVar8,puVar10_h[1],
                     puVar10_h[3],puVar10[0xb]);
        check_kernel_call_success_10459fea(0x3e8);
        goto LAB_10488ce2;
      }
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
      iVar3 = (int)(uintptr_t)af_pint_disp_screen_get_instance();
      *(uint32_t *)(iVar3 + 0x6c) = 0;
      frame_.puStack_68 = (uint32_t *)af_pint_disp_screen_get_instance();
    }
    set_byte_at_offset_0x4f(param_1,1);
  }
LAB_10488ce2:
  cVar5 = read_byte_at_offset_79(param_1);
  if (cVar5 == '\0') {
    uVar9 = 2;
    frame_.iStack_6c = 1;
    do {
      puVar10_h[1] = 7;
      puVar10_h[3] = 0xff;
      puVar10[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),uVar9 & 0xffff,0,&DAT_105b3564/*ROM*/,puVar10_h[1],
                   puVar10_h[3],puVar10[0xb]);
      puVar10_h[1] = 7;
      puVar10_h[3] = 0xff;
      puVar10[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),uVar9 + 1 & 0xffff,0,&DAT_105b3564/*ROM*/,puVar10_h[1],
                   puVar10_h[3],puVar10[0xb]);
      puVar10_h[1] = 7;
      puVar10_h[3] = 0xff;
      puVar10[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),uVar9 + 2 & 0xffff,0,&DAT_105b3564/*ROM*/,puVar10_h[1],
                   puVar10_h[3],puVar10[0xb]);
      uVar9 = uVar9 + 3;
      frame_.iStack_6c = frame_.iStack_6c + -1;
    } while (-1 < frame_.iStack_6c);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),uVar2 & 0xffff,0,&DAT_105b3568/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    puVar10[0xb] = 0xd;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),1,7,&DAT_105b356c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    iVar3 = uVar2 * 2;
    uVar1 = *(uint16_t *)(DAT_105b2df0/*ROM*/ + iVar3);
    puVar10_h[1] = 7;
    puVar10_h[3] = uVar1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),2,2,&DAT_105b357c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    if (*(char *)((int)param_1 + 0x4e) == '\0') {
      puVar8 = &DAT_105b35ac/*ROM*/;
    }
    else {
      puVar8 = &DAT_105b3594/*ROM*/;
    }
    uVar1 = *(uint16_t *)(DAT_105b2e04/*ROM*/ + iVar3);
    puVar10_h[1] = 7;
    puVar10_h[3] = uVar1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),3,2,puVar8,puVar10_h[1],puVar10_h[3],
                 puVar10[0xb]);
    uVar1 = *(uint16_t *)(DAT_105b2e18/*ROM*/ + iVar3);
    puVar10_h[1] = 7;
    puVar10_h[3] = uVar1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,2,&DAT_105b35c4/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    uVar1 = *(uint16_t *)(DAT_105b2e2c/*ROM*/ + iVar3);
    puVar10_h[1] = 7;
    puVar10_h[3] = uVar1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),5,2,&DAT_105b35dc/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    uVar1 = *(uint16_t *)(DAT_105b2e40/*ROM*/ + iVar3);
    puVar10_h[1] = 7;
    puVar10_h[3] = uVar1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),6,2,&DAT_105b35f4/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    uVar1 = *(uint16_t *)(DAT_105b2e54/*ROM*/ + iVar3);
    puVar10_h[1] = 7;
    puVar10_h[3] = uVar1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),7,2,&DAT_105b360c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),8,2,&DAT_105b3624/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),8,8,&DAT_105b362c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 1;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),8,0x12,&DAT_105b3634/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
    puVar10_h[1] = 7;
    puVar10_h[3] = 0xff;
    puVar10[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),8,0x16,&DAT_105b363c/*ROM*/,puVar10_h[1],
                 puVar10_h[3],puVar10[0xb]);
  }
  clear_flag_at_offset_0x4c_10488f62(param_1);
  clear_byte_at_offset_0x4d_10488f82(param_1);
  heap_free_if_flagged(&frame_.uStack_9,2);
  return frame_.puStack_68;
}
