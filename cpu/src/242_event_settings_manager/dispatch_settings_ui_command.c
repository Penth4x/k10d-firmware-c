/* @k10d dispatch_settings_ui_command @ 0x104d0870
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "event_ctx_subsys_mgr.h"
#include "camera_settings_store.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_settings_ui_command(cls_105b9bd0 *param_1,uint32_t param_2,uint32_t *param_3)

{
  uint8_t uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  byte bVar13;
  uint16_t *puVar7;
  bool bVar14;
  uint uVar8;
  uint32_t uVar9;
  void *pvVar10;
  int iVar11;
  uint32_t uVar12;
  uint32_t *puVar15;
  int iVar16;
  uint8_t *puVar17;
  /* stock frame offsets 0x60..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_60[16];
    uint8_t pad_0_[20];
    int iStack_3c;
    uint8_t pad_1_[16];
    uint32_t uStack_28;
    uint16_t auStack_24[3];
    uint8_t pad_2_[1];
    uint8_t uStack_1d;
    uint16_t auStack_1c[4];
    uint16_t auStack_14[4];
    uint32_t uStack_c;
  } frame_;
  puVar17 = frame_.auStack_60;
  uVar1 = *(uint8_t *)((int)param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
  iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x18)), (int)(1));
  bVar14 = false;
  if ((iVar2 == 2) || (iVar2 == 3)) {
    bVar14 = true;
  }
  if (!bVar14) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    iVar2 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar2 = *(int *)(iVar2 + 4);
    puVar15 = &param_1->field_0x10;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
    iVar2 = set_mode_flag_and_update_ctrl(iVar2,(int)puVar15,1,4);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      return 0;
    }
    break;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      if (iVar2 == 0) {
        pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
        iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
        first_run_set_flag_a((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
        return 0;
      }
      if (iVar2 == 1) {
        pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
        iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
        camera_settings_store_set_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
        return 0;
      }
      if (iVar2 == 2) {
        pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
        iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
        first_run_set_flag_b((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
        return 0;
      }
      if (iVar2 != 3) {
        return 0x83;
      }
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
      camera_settings_store_set_init_magic_14((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
      return 0;
    }
    break;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    bVar14 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar14) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    uVar9 = 0;
    if (iVar2 == 0) {
      iVar2 = first_run_flag_a_done((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else if (iVar2 == 1) {
      iVar2 = camera_settings_store_is_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else if (iVar2 == 2) {
      iVar2 = first_run_flag_b_done((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = camera_settings_store_is_init_magic_14((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else {
      uVar12 = 0;
      uVar9 = 0x83;
    }
    goto LAB_104d0eca;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      camera_settings_store_set_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
      return 0;
    }
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    bVar14 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar14) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    iVar2 = camera_settings_store_is_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)(iVar2 != 0), 0);
    return 0;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      frame_.uStack_28 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      frame_.uStack_28 = frame_.uStack_28 & 0xffff;
      uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
      uVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 2);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 3);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 4);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 5);
      puVar17[3] = 0;
      puVar17[7] = 0;
      puVar17[0xb] = 0;
      puVar7 = frame_.auStack_24;
      puVar17[0xf] = 0;
      alloc_and_init_small_struct_1045c524(puVar7,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar17[3],puVar17[7],puVar17[0xb],puVar17[0xf]);
      store_second_word(puVar7,frame_.uStack_28);
      set_clamped_byte_field(puVar7,uVar8 & 0xff);
      clamp_and_store_byte_at_offset3(puVar7,uVar3 & 0xff,0);
      store_capped_byte_at_offset(puVar7,uVar4 & 0xff);
      store_clamped_byte_at_offset_6(puVar7,uVar5 & 0xff);
      store_clamped_byte_at_offset_7(puVar7,uVar6 & 0xff);
      iVar2 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
      iVar16 = *(int *)(iVar2 + 4);
      rtc_clock_set_local_time((RtcClock *)(uintptr_t)(iVar16), puVar7);
      iVar2 = 8;
      do {
        iVar11 = iVar2 + -1;
        *(uint8_t *)((int)frame_.auStack_24 + iVar2 + 7) = *(uint8_t *)((int)frame_.auStack_24 + iVar2 + -1)
        ;
        iVar2 = iVar11;
      } while (iVar11 != 0);
      rtc_clock_hw_read_time((RtcClock *)(uintptr_t)(iVar16), frame_.auStack_24 + 4);
      free_heap_if_flag_set_1045c56c(frame_.auStack_24 + 4,2);
      goto LAB_104d0da6;
    }
    break;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 6);
    iVar2 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    uVar12 = *(uint32_t *)(iVar2 + 4);
    puVar17[3] = 0;
    puVar17[7] = 0;
    puVar17[0xb] = 0;
    puVar7 = frame_.auStack_14;
    puVar17[0xf] = 0;
    alloc_and_init_small_struct_1045c524(puVar7,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar17[3],puVar17[7],puVar17[0xb],puVar17[0xf]);
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(uVar12), puVar7);
    uVar12 = read_first_word_1045c66c(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, 0);
    bVar13 = read_byte_at_offset_two(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 1);
    bVar13 = read_byte_at_offset_three(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 2);
    bVar13 = read_byte_at_offset_5(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 3);
    bVar13 = read_byte_at_offset_six(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 4);
    bVar13 = read_byte_at_offset_seven(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 5);
LAB_104d0da6:
    free_heap_if_flag_set_1045c56c(puVar7,2);
    return 0;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      if (iVar2 == 0) {
        camera_settings_store_reset_defaults_all((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
        return 0;
      }
      if (iVar2 != 1) {
        if (iVar2 == 2) {
          pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
          camera_settings_store_reset_defaults_user_mode((CameraSettingsStore *)(uintptr_t)(pvVar10),uVar12);
          return 0;
        }
        return 0x83;
      }
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
      camera_settings_store_reset_defaults_bank((CameraSettingsStore *)(uintptr_t)(pvVar10),uVar12);
      return 0;
    }
    break;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    uVar12 = validate_and_set_setting((int)param_1,iVar2,uVar8);
    return uVar12;
  case 9:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    frame_.uStack_c = 0;
    uVar9 = read_setting_from_object((int)param_1,iVar2,&frame_.uStack_c);
    uVar12 = frame_.uStack_c;
LAB_104d0eca:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, 0);
    return uVar9;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    pvVar10 = (void *)settings_snap_get_header_a((SettingsSnapshot *)(uintptr_t)(param_3));
    if ((int)pvVar10 < 1) {
      return 0x83;
    }
    if ((int)pvVar10 < 0x29) {
      iVar11 = heap_alloc_2((int)pvVar10);
      iVar16 = 0;
      iVar2 = (int)pvVar10 + -3;
      if (2 < iVar2) {
        do {
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16);
          *(char *)(iVar11 + iVar16) = (char)uVar12;
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16 + 1);
          *(char *)(iVar11 + iVar16 + 1) = (char)uVar12;
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16 + 2);
          *(char *)(iVar11 + iVar16 + 2) = (char)uVar12;
          iVar2 = iVar2 + -3;
          iVar16 = iVar16 + 3;
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16);
        *(char *)(iVar11 + iVar16) = (char)uVar12;
        iVar16 = iVar16 + 1;
      }
      camera_settings_store_copy_bank_bytes_a((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),iVar11,pvVar10,0);
      heap_free_2((cls_105c0074 *)iVar11);
      return 0;
    }
    return 0x83;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0x28);
    iVar16 = 0;
    frame_.iStack_3c = 7;
    iVar2 = 0xb0;
    do {
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 1,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 1);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 2,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 2);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 3,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 3);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 4,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 4);
      iVar16 = iVar16 + 5;
      iVar2 = iVar2 + 5;
      frame_.iStack_3c = frame_.iStack_3c + -1;
    } while (-1 < frame_.iStack_3c);
    return 0;
  default:
    return 0x81;
  }
  return 0x82;
}
