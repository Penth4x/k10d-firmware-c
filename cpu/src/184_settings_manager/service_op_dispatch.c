/* @k10d service_op_dispatch @ 0x10487a9c
 * name: verified (structural evidence: decomp + reachability scan; the ROM/EEPROM dumper mechanism)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Card-based service-operation executor driven by the MODSET flag array: per flag, builds
 *   a status label, runs the card read/write worker (read_eeprom_blocks_to_heap/10470158)
 *   and shows WAIT/COMPLETE/ERROR. Handles CPU_ROM_STORE / DSP_ROM_STORE / EEPROM_STORE /
 *   adjust-data dumps to C: files. ZERO callers on 1.31 (reachable only by reviving the
 *   MODSET task).
 * summary:
 *   VERIFIED: decomp + reachability scan; the ROM/EEPROM dumper mechanism
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "release_aging_screen.h"
#include "svc_screen_base.h"
#include "af_pint_disp_screen.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_channel_mgr.h"
#include "si_all_on_screen.h"
#include "lens_com_check_screen.h"
#include "service_ctrl.h"

/* WARNING: Instruction at (ram,0x1048803e) overlaps instruction at (ram,0x1048803c)
    */
/* DEAD CODE: zero callers. The else-if family dispatch V2/V3 patched. DO NOT PATCH */

uint32_t service_op_dispatch(int *param_1,char *param_2,void *param_3,void *param_4)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  void *pvVar6;
  int iVar7;
  bool bVar8;
  char *pcVar9;
  uint8_t *puVar10;
  int *piVar11;
  uint8_t *puVar12;
  uint16_t *puVar12_h;
  /* stock frame offsets 0xf4..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_f4[3];
    uint8_t pad_0_[16];
    uint32_t uStack_d8;
    uint8_t pad_1_[40];
    uint8_t auStack_ac[80];
    uint8_t auStack_5c[83];
    uint8_t uStack_9;
  } frame_;
  puVar12 = (uint8_t *)frame_.auStack_f4;
  puVar12_h = (uint16_t *)frame_.auStack_f4;
  frame_.uStack_d8 = 0;
  heap_alloc_one_byte_1045926e((int)&frame_.uStack_9);
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
  if (param_2[4] == '\0') {
    if (param_2[10] == '\0') {
      if (param_2[9] == '\0') {
        if (param_2[0xb] == '\0') {
          if (param_2[0xc] == '\0') {
            if (param_2[8] == '\0') {
              if (param_2[0x10] == '\0') {
                if (param_2[0x11] == '\0') {
                  if (param_2[0x14] == '\0') {
                    frame_.uStack_d8 = 0;
                    cVar1 = *param_2;
                    if (cVar1 != '\0') {
                      svc_set_debug_mode_flag((ServiceCtrl *)(uintptr_t)(*param_1),cVar1 == '\x01');
                    }
                    cVar2 = param_2[1];
                    if (cVar2 != '\0') {
                      svc_set_cfdoor_open_flag((ServiceCtrl *)(uintptr_t)(*param_1),cVar2 == '\x01');
                    }
                    cVar3 = param_2[2];
                    if (cVar3 != '\0') {
                      svc_set_write_cf_vndr_flag((ServiceCtrl *)(uintptr_t)(*param_1),cVar3 == '\x01');
                    }
                    cVar4 = param_2[3];
                    if (cVar4 != '\0') {
                      svc_set_script_en_mode_flag((ServiceCtrl *)(uintptr_t)(*param_1),cVar4 == '\x01');
                    }
                    cVar5 = param_2[0x16];
                    if (cVar5 != '\0') {
                      svc_set_sw_debug_menu_flag((ServiceCtrl *)(uintptr_t)(*param_1),cVar5 == '\x01');
                    }
                    if (param_2[0xe] != '\0') {
                      eeprom_svc_clear_iccd_pint((ServiceCtrl *)(uintptr_t)(*param_1));
                    }
                    if (cVar5 != '\0' ||
                        (cVar4 != '\0' || (cVar3 != '\0' || (cVar2 != '\0' || cVar1 != '\0')))) {
                      svc_settings_sync_and_save_all((ServiceCtrl *)(uintptr_t)(*param_1));
                    }
                    if (param_2[0x15] == '\0') {
                      if (param_2[5] == '\0') {
                        if (param_2[6] == '\0') {
                          if (param_2[7] == '\0') {
                            if (param_2[0xd] == '\0') {
                              if (param_2[0xf] == '\0') {
                                if (param_2[0x12] == '\0') {
                                  if (param_2[0x13] != '\0') {
                                    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
                                    frame_.uStack_d8 = get_lens_fw_update_singleton();
                                  }
                                }
                                else {
                                  iVar7 = cpucom_channel_mgr_get_instance();
                                  piVar11 = *(int **)(iVar7 + 0x14);
                                  write_byte_to_virtual_object(piVar11,0xe,1);
                                  cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(piVar11), param_1 + 0x18);
                                }
                              }
                              else {
                                svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
                                frame_.uStack_d8 = si_all_on_screen_get_instance();
                              }
                            }
                            else {
                              svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
                              iVar7 = (int)(uintptr_t)af_pint_disp_screen_get_instance();
                              *(uint32_t *)(iVar7 + 0x6c) = 1;
                              frame_.uStack_d8 = (uint32_t)(uintptr_t)af_pint_disp_screen_get_instance();
                            }
                          }
                          else {
                            svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
                             frame_.uStack_d8 = lens_com_check_screen_get_instance();
                          }
                        }
                        else {
                          svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
                          frame_.uStack_d8 = (uint32_t)(uintptr_t)release_aging_screen_get_instance();
                        }
                      }
                      else {
                        frame_.uStack_d8 = get_singleton_object_ptr();
                      }
                    }
                    else {
                      frame_.uStack_d8 = get_or_create_singleton_object_104882d0();
                    }
                  }
                  else {
                    frame_.uStack_d8 = get_lens_fw_update_object();
                  }
                }
                else {
                  pvVar6 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
                  format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b3330/*ROM*/,pvVar6,param_4);
                  bVar8 = svc_dsp_adj_dat_load_from_sd((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
                  if (bVar8) {
                    pcVar9 = &DAT_105b3340/*ROM*/;
                  }
                  else {
                    pcVar9 = &DAT_105b334c/*ROM*/;
                  }
                  format_string_to_buffer_10545140(frame_.auStack_ac,pcVar9,pvVar6,param_4);
                  puVar12_h[1] = 0xb;
                  puVar12_h[3] = 0xff;
                  puVar12[0xb] = 0;
                  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                               puVar12_h[3],puVar12[0xb]);
                  cVar1 = *(volatile char *)((int)param_1 + 0x31);
                  while (cVar1 == '\0') {
                    cVar1 = *(volatile char *)((int)param_1 + 0x31);
                  }
                }
              }
              else {
                pvVar6 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
                format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b3308/*ROM*/,pvVar6,param_4);
                iVar7 = svc_dsp_adj_dat_save_to_sd((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
                if (iVar7 == 0) {
                  pcVar9 = &DAT_105b3324/*ROM*/;
                }
                else {
                  pcVar9 = &DAT_105b3318/*ROM*/;
                }
                format_string_to_buffer_10545140(frame_.auStack_ac,pcVar9,pvVar6,param_4);
                puVar12_h[1] = 0xb;
                puVar12_h[3] = 0xff;
                puVar12[0xb] = 0;
                svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                             puVar12_h[3],puVar12[0xb]);
                cVar1 = *(volatile char *)((int)param_1 + 0x31);
                while (cVar1 == '\0') {
                  cVar1 = *(volatile char *)((int)param_1 + 0x31);
                }
              }
            }
            else {
              format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b32fc/*ROM*/,param_3,param_4);
              svc_cpu_adj_flg_clear((ServiceCtrl *)(uintptr_t)(*param_1));
              puVar12_h[1] = 0xb;
              puVar12_h[3] = 0xff;
              puVar12[0xb] = 0;
              svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                           puVar12_h[3],puVar12[0xb]);
              cVar1 = *(volatile char *)((int)param_1 + 0x31);
              while (cVar1 == '\0') {
                cVar1 = *(volatile char *)((int)param_1 + 0x31);
              }
            }
          }
          else {
            format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b32bc/*ROM*/,param_3,param_4);
            puVar12_h[1] = 0xb;
            puVar12_h[3] = 0xff;
            puVar12[0xb] = 0;
            pvVar6 = (void *)0x8;
            puVar10 = frame_.auStack_ac;
            svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                         puVar12_h[3],puVar12[0xb]);
            format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b32c4/*ROM*/,pvVar6,puVar10);
            pvVar6 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
            format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b32d0/*ROM*/,pvVar6,puVar10);
            iVar7 = rom_dump_main_flash_to_sd((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
            if (iVar7 == 0) {
              format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b32e4/*ROM*/,pvVar6,puVar10);
            }
            format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b32f0/*ROM*/,pvVar6,puVar10);
            puVar12_h[1] = 0xb;
            puVar12_h[3] = 0xff;
            puVar12[0xb] = 0;
            svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                         puVar12_h[3],puVar12[0xb]);
            cVar1 = *(volatile char *)((int)param_1 + 0x31);
            while (cVar1 == '\0') {
              cVar1 = *(volatile char *)((int)param_1 + 0x31);
            }
          }
        }
        else {
          format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b3288/*ROM*/,param_3,param_4);
          puVar12_h[1] = 0xb;
          puVar12_h[3] = 0xff;
          puVar12[0xb] = 0;
          pvVar6 = (void *)0x8;
          puVar10 = frame_.auStack_ac;
          svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                       puVar12_h[3],puVar12[0xb]);
          format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b3290/*ROM*/,pvVar6,puVar10);
          pvVar6 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
          format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b329c/*ROM*/,pvVar6,puVar10);
          iVar7 = rom_dump_companion_to_sd((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
          if (iVar7 == 0) {
            format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b32b0/*ROM*/,pvVar6,puVar10);
          }
          puVar12_h[1] = 0xb;
          puVar12_h[3] = 0xff;
          puVar12[0xb] = 0;
          svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                       puVar12_h[3],puVar12[0xb]);
          cVar1 = *(volatile char *)((int)param_1 + 0x31);
          while (cVar1 == '\0') {
            cVar1 = *(volatile char *)((int)param_1 + 0x31);
          }
        }
      }
      else {
        format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b323c/*ROM*/,param_3,param_4);
        puVar12_h[1] = 0xb;
        puVar12_h[3] = 0xff;
        puVar12[0xb] = 0;
        pvVar6 = (void *)0x8;
        puVar10 = frame_.auStack_ac;
        svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),3,8,frame_.auStack_ac,puVar12_h[1],
                     puVar12_h[3],puVar12[0xb]);
        format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b3244/*ROM*/,pvVar6,puVar10);
        pvVar6 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
        format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b3250/*ROM*/,pvVar6,puVar10);
        iVar7 = eeprom_svc_save_body_csv((ServiceCtrl *)(uintptr_t)(*param_1),&DAT_105b3260/*ROM*/);
        if (iVar7 == 0) {
          format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b327c/*ROM*/,pvVar6,puVar10);
        }
        else {
          pvVar6 = (void *)0x0;
          iVar7 = eeprom_svc_load_verify_body_csv((ServiceCtrl *)(uintptr_t)(*param_1),(int)frame_.auStack_5c,0);
          if (iVar7 == 0) {
            format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b3270/*ROM*/,pvVar6,puVar10);
          }
        }
        puVar12_h[1] = 0xb;
        puVar12_h[3] = 0xff;
        puVar12[0xb] = 0;
        svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),3,8,frame_.auStack_ac,puVar12_h[1],
                     puVar12_h[3],puVar12[0xb]);
        cVar1 = *(volatile char *)((int)param_1 + 0x31);
        while (cVar1 == '\0') {
          cVar1 = *(volatile char *)((int)param_1 + 0x31);
        }
      }
    }
    else {
      format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b3214/*ROM*/,param_3,param_4);
      pvVar6 = (void *)get_kernel_object_id((uint32_t)(&frame_.uStack_9));
      format_string_to_buffer_10545140(frame_.auStack_5c,&DAT_105b3220/*ROM*/,pvVar6,param_4);
      iVar7 = eeprom_svc_save_body_csv((ServiceCtrl *)(uintptr_t)(*param_1),frame_.auStack_5c);
      if (iVar7 == 0) {
        format_string_to_buffer_10545140(frame_.auStack_ac,&DAT_105b3230/*ROM*/,pvVar6,param_4);
      }
      puVar12_h[1] = 0xb;
      puVar12_h[3] = 0xff;
      puVar12[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,8,frame_.auStack_ac,puVar12_h[1],
                   puVar12_h[3],puVar12[0xb]);
      cVar1 = *(volatile char *)((int)param_1 + 0x31);
      while (cVar1 == '\0') {
        cVar1 = *(volatile char *)((int)param_1 + 0x31);
      }
    }
  }
  else {
    svc_usr_dat_clear_reset_all((ServiceCtrl *)(uintptr_t)(*param_1));
    svc_menu_display_dispatch((ServiceCtrl *)(uintptr_t)(*param_1),2,1,__frv_reg_unset(7));
    cVar1 = *(volatile char *)((int)param_1 + 0x31);
    while (cVar1 == '\0') {
      cVar1 = *(volatile char *)((int)param_1 + 0x31);
    }
  }
  heap_free_if_flagged(&frame_.uStack_9,2);
  return frame_.uStack_d8;
}
