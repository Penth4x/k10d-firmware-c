/* @k10d dispatch_lens_comm_command @ 0x104e80f4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 254_factory_screen (unit names are model-proposed)
 * purpose:
 *   Dispatches a two-byte command code to read or write lens data via the KAF interface.
 * summary:
 *   The function reads a command type and sub-command from param_3, then branches on these
 *   values to perform specific lens operations. It uses settings_snap_set_header_b to set
 *   the expected response length, settings_snap_get_word to read response
 *   bytes, and settings_snap_set_word to write request bytes. Specific cases handle
 *   reading/writing focus distance, aperture values, and lens identification data, with
 *   some branches updating internal state at param_1+0x38.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_record_helpers.h"
#include "mode_state_ctrl_107.h"
#include "shooting_mode_ctrl.h"
#include "rtos_event_flag.h"
#include "img_proc_subsys_mgr.h"
#include "rtos_msg_task.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "settings_snapshot.h"
#include "shooting_ctrl_ops_b.h"
#include "camera_mode_ops_a.h"

/* WARNING: Instruction at (ram,0x104e812c) overlaps instruction at (ram,0x104e812a)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_lens_comm_command(cls_105c1610 *param_1,uint32_t param_2,int param_3)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint uStack_18;
  
  uint8_t tail_[12];
} _cfg_20;
  char cVar1;
  uint8_t cVar2;
  uint32_t *puVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint32_t uVar9;
  ushort uVar10;
  int iVar11;
  void *pvVar12;
  uint32_t *puVar13;
  uint32_t auStack_6c[1];
  uint32_t auStack_38[5];
  uint uStack_24;
  puVar13 = (uint32_t *)auStack_6c;
  cVar1 = *(char *)(param_3 + 0x858);
  cVar2 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  uVar4 = 0x81;
  if (cVar1 != '\x02') {
    param_1->field_0x184 = param_2;
    if (cVar1 != '\x03') {
      if (cVar1 != '\x10') {
        return 0x81;
      }
      if (cVar2 != '\x05') {
        return 0x81;
      }
      iVar11 = param_1->field_0x38;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar11 = smc_wait_sensor_and_trigger(iVar11,uVar4);
      if (iVar11 == 0) {
        return 0x82;
      }
      goto LAB_104e8df4;
    }
    switch(cVar2) {
    case '\0':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar6 = param_1->field_0x38;
      iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      *(bool *)(iVar6 + 0x1570) = iVar11 != 0;
      break;
    case '\x01':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar7 = 1;
      if (*(char *)(param_1->field_0x38 + 0x1570) == '\0') {
        uVar7 = 0;
      }
      goto LAB_104e8d86;
    case '\x02':
      iVar11 = nv_settings_subsystem_get_instance();
      nv_settings_mgr_get_module(*(void **)(iVar11 + 4),8);
      uVar4 = return_sram_address_0x8001e320();
      uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      store_value_at_offset_four_10435b50(uVar4,uVar9);
      break;
    case '\x03':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      iVar11 = nv_settings_subsystem_get_instance();
      nv_settings_mgr_get_module(*(void **)(iVar11 + 4),8);
      iVar11 = return_sram_address_0x8001e320();
      uVar7 = get_field_at_offset_four_10435b56(iVar11);
      goto LAB_104e8d86;
    case '\x04':
      iVar11 = nv_settings_subsystem_get_instance();
      nv_settings_mgr_get_module(*(void **)(iVar11 + 4),9);
      uVar4 = return_sram_address_104357ec();
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      write_two_bytes_at_offset_four_1043561e(uVar4,uVar7 & 0xffff);
      uVar4 = return_sram_address_104357ec();
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      write_two_bytes_to_offset_six_10435624(uVar4,uVar7 & 0xffff);
      uVar4 = return_sram_address_104357ec();
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      write_two_bytes_at_offset_eight_1043562a(uVar4,uVar7 & 0xffff);
      uVar4 = return_sram_address_104357ec();
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
      store_two_bytes_at_offset_ten(uVar4,uVar7 & 0xffff);
      break;
    case '\x05':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      iVar11 = nv_settings_subsystem_get_instance();
      nv_settings_mgr_get_module(*(void **)(iVar11 + 4),9);
      iVar11 = return_sram_address_104357ec();
      uVar10 = read_offset_four_10435660(iVar11);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar10, 0);
      iVar11 = return_sram_address_104357ec();
      uVar10 = read_offset_six_word_10435666(iVar11);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar10, 1);
      iVar11 = return_sram_address_104357ec();
      uVar10 = read_offset_eight_word(iVar11);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar10, 2);
      iVar11 = return_sram_address_104357ec();
      uVar10 = read_offset_10_field(iVar11);
      uVar7 = (uint)uVar10;
      goto LAB_104e8cf0;
    case '\x06':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      if (iVar11 == 0xff) {
        iVar11 = *(int *)(param_1->field_0x38 + 0x15d0);
      }
      iVar11 = forward_field_and_param_104e8f54((int)param_1,iVar11);
      if (iVar11 == 0) {
        return 0x82;
      }
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(*(int *)(iVar11 + 0x7e4) + 0x28), 0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(*(int *)(iVar11 + 0x7e4) + 0x2c), 1);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(*(int *)(iVar11 + 0x7e4) + 0x30), 2);
      uVar7 = *(uint *)(*(int *)(iVar11 + 0x7e4) + 0x34);
      goto LAB_104e8cf0;
    case '\a':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      if (iVar11 == 0xff) {
        iVar11 = *(int *)(param_1->field_0x38 + 0x15d0);
      }
      iVar11 = forward_field_and_param_104e8f54((int)param_1,iVar11);
      if (iVar11 == 0) {
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0, 0);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0, 1);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0, 2);
        iVar11 = 3;
        goto LAB_104e8244;
      }
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)*(ushort *)(iVar11 + 0x624), 0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)*(ushort *)(iVar11 + 0x626), 1);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)*(ushort *)(iVar11 + 0x628), 2);
      uVar7 = (uint)*(ushort *)(iVar11 + 0x62a);
LAB_104e8cf0:
      iVar11 = 3;
      goto LAB_104e8182;
    case '\b':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar6 = param_1->field_0x38;
      iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      *(bool *)(iVar6 + 0x1571) = iVar11 == 0;
      break;
    case '\t':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      if (*(char *)(param_1->field_0x38 + 0x1571) == '\0') {
        uVar7 = 1;
      }
      else {
        uVar7 = 0;
      }
LAB_104e8d86:
      iVar11 = 0;
      goto LAB_104e8182;
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case '\x0e':
    case '\x10':
    case '\x11':
    case '\x12':
      goto LAB_104e8dfa;
    case '\x0f':
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      uVar7 = *(uint *)(param_1->field_0x38 + 0x14e8);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(param_1->field_0x38 + 0x14e4), 0);
      goto LAB_104e8dbe;
    default:
      goto LAB_104e8dfa;
    }
    goto LAB_104e8df4;
  }
  param_1->field_0x184 = param_2;
  switch(cVar2) {
  case '\0':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar4 = call_helper_with_offset_0x38_104e8f3c((int)param_1);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4, 0);
    uVar7 = return_constant_0x1ff((uint32_t)(param_1));
    goto LAB_104e8dbe;
  case '\x01':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar11 == 0xff) {
      iVar11 = *(int *)(param_1->field_0x38 + 0x15d0);
    }
    iVar11 = forward_field_and_param_104e8f54((int)param_1,iVar11);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    if ((iVar6 == 7) || (iVar6 == 9)) {
      uVar4 = 0xb;
    }
    else if (iVar6 == 8) {
      uVar4 = 0xc;
    }
    else if (iVar6 == 0) {
      uVar4 = 0;
    }
    else if (iVar6 == 1) {
      uVar4 = 1;
    }
    else if (iVar6 == 2) {
      if (iVar5 == 0) {
        uVar4 = 2;
      }
      else if (iVar5 == 1) {
        uVar4 = 3;
      }
      else {
        uVar4 = 4;
      }
    }
    else if (iVar6 == 3) {
      if (iVar5 == 0) {
        uVar4 = 5;
      }
      else if (iVar5 == 1) {
        uVar4 = 6;
      }
      else {
        uVar4 = 7;
      }
    }
    else if (iVar6 == 4) {
      if (iVar5 != 0) {
        if (iVar5 == 1) {
          uVar4 = 9;
        }
        else {
          uVar4 = 10;
        }
      }
      else {
        uVar4 = 8;
      }
    }
    else if (iVar5 != 0) {
      uVar4 = 3;
      if (iVar5 != 1) {
        uVar4 = 4;
      }
    }
    else {
      uVar4 = 2;
    }
    if (iVar11 == 0) {
      return 0x82;
    }
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    uVar4 = initialize_mode_context((int)(param_1),(int *)(iVar11),(int)(uVar4),(int)(iVar6 != 0));
    return uVar4;
  case '\x02':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar11 == 0xff) {
      iVar11 = *(int *)(param_1->field_0x38 + 0x15d0);
    }
    iVar11 = forward_field_and_param_104e8f54((int)param_1,iVar11);
    if (iVar11 == 0) {
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0, 0);
      iVar11 = 1;
LAB_104e8244:
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0, iVar11);
      return 0x82;
    }
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x84), 0);
    uVar7 = (uint)(*(int *)(iVar11 + 0x104) << 2) / 3;
    goto LAB_104e8dbe;
  case '\x03':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (param_1->field_0x180 != 0) {
      return 0x82;
    }
    iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar11 == 0xfe) {
      iVar11 = call_helper_with_offset_0x38_104e8f66((int)param_1);
      if (iVar11 == 0) {
        return 0x82;
      }
    }
    else {
      if (iVar11 == 0xff) {
        iVar11 = *(int *)(param_1->field_0x38 + 0x15d0);
      }
      iVar11 = call_helper_with_offset_0x38_104e9fae((int)param_1,iVar11);
      if (iVar11 == 0) {
        return 0x82;
      }
    }
    break;
  case '\x04':
    iVar6 = param_1->field_0x38;
    uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    iVar6 = smc_store_and_call_helper(iVar6,uVar4,iVar11,(short)uVar9);
    iVar11 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
    iVar11 = *(int *)(iVar11 + 0x78);
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0xe);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)(iVar6 != 0), 0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x50), 1);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x54), 2);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x58), 3);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x5c), 4);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x40), 5);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x44), 6);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x48), 7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x4c), 8);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x30), 9);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x34), 10);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x38), 0xb);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), *(uint32_t *)(iVar11 + 0x3c), 0xc);
    uVar7 = 0x2b00;
    iVar11 = 0xd;
    goto LAB_104e8182;
  case '\x05':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = param_1->field_0x38;
    iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    *(bool *)(iVar6 + 0x1576) = iVar11 != 0;
    break;
  case '\x06':
    smc_invoke_virtual_method_on_object_10419afe(param_1->field_0x38,&_cfg_20.uStack_20);
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), _cfg_20.uStack_20, 0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), _cfg_20.uStack_1c, 1);
    iVar11 = 2;
    uVar7 = _cfg_20.uStack_18;
    goto LAB_104e8182;
  case '\a':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar11 = param_1->field_0x38;
    uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    smc_invoke_virtual_method_on_object_10419b48(iVar11,uVar4);
    break;
  case '\b':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar4 = smc_invoke_virtual_slot_10_10419b66(param_1->field_0x38);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4, 0);
    iVar11 = smc_check_virtual_slot_15_result(param_1->field_0x38);
    uVar7 = (uint)(iVar11 != 0);
LAB_104e8dbe:
    iVar11 = 1;
    goto LAB_104e8182;
  case '\t':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0x3c, 0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 0x14, 1);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), 8, 2);
    uVar7 = 4;
    goto LAB_104e8cf0;
  case '\n':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar11 = forward_field_and_param_104e8f54((int)param_1,iVar11);
    if (iVar11 == 0) {
      uVar7 = 0;
    }
    else {
      iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
      (((vtbl_entry*)(*(int *)(iVar11 + 0x8d4)))[24].fn)
                (((vtbl_entry*)(*(int *)(iVar11 + 0x8d4)))[24].adj + iVar11,0,1,0);
      *(uint8_t *)(*(int *)(iVar11 + 0x7f8) + 0x38) = 0;
      field_setter(iVar11 + 0x2ac,0xd,9);
      *(uint8_t *)(*(int *)(iVar11 + 0x7f8) + 0xe1) = 1;
      *(uint8_t *)(*(int *)(iVar11 + 0x7f8) + 0xc0) = 1;
      *(bool *)(*(int *)(iVar11 + 0x7f8) + 0xc1) = iVar6 != 0;
      *(uint *)(*(int *)(iVar11 + 0x7f8) + 0xc4) = uVar7 & 0xffff;
      *(uint *)(*(int *)(iVar11 + 0x7f8) + 200) = uVar8 & 0xffff;
      *(uint32_t *)(iVar11 + 0x10) = 0x600001;
      *(uint32_t **)(iVar11 + 8) = &param_1->field_0x4;
      *(uint32_t *)(iVar11 + 0xc) = *(uint32_t *)(iVar11 + 0x7f8);
      *(int *)(iVar11 + 0x14) = iVar11;
      iVar6 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
      iVar6 = *(int *)(iVar6 + 0xc);
      puVar3 = &param_1->field_0x188;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x40);
      rtos_msg_task_send((RtosMsgTask *)(iVar6 + 8), (char *)(iVar11 + 8), 0x2);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x40, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x40);
      cVar1 = *(char *)(*(int *)(iVar11 + 0x7f8) + 0x216c);
      if (cVar1 != '\0') {
        iVar6 = camera_settings_mgr_get_instance();
        pvVar12 = *(void **)(iVar6 + 8);
        settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar12));
        iVar6 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
        uVar7 = check_object_property_43(*(int *)(iVar6 + 0x74));
        if (uVar7 == 0) {
          camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar12),0,0,*(uint16_t *)(*(int *)(iVar11 + 0x7f8) + 0x120));
          camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar12),0,1,*(uint16_t *)(*(int *)(iVar11 + 0x7f8) + 0x126));
          camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar12),0,2,*(uint16_t *)(*(int *)(iVar11 + 0x7f8) + 0x122));
          camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar12),0,3,*(uint16_t *)(*(int *)(iVar11 + 0x7f8) + 0x124));
        }
        else {
          uVar10 = *(ushort *)(*(int *)(iVar11 + 0x7f8) + 0x120);
          *puVar13 = 0;
          camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar12),0,0,(uint)uVar10,*puVar13);
          uVar10 = *(ushort *)(*(int *)(iVar11 + 0x7f8) + 0x126);
          *puVar13 = 0;
          camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar12),0,1,(uint)uVar10,*puVar13);
          uVar10 = *(ushort *)(*(int *)(iVar11 + 0x7f8) + 0x122);
          *puVar13 = 0;
          camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar12),0,2,(uint)uVar10,*puVar13);
          uVar10 = *(ushort *)(*(int *)(iVar11 + 0x7f8) + 0x124);
          *puVar13 = 0;
          camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar12),0,3,(uint)uVar10,*puVar13);
        }
      }
      uVar7 = (uint)(cVar1 != '\0');
    }
    goto LAB_104e8d86;
  case '\v':
    auStack_38[0] = 0;
    auStack_38[1] = 0;
    auStack_38[2] = 0;
    auStack_38[3] = 0;
    auStack_38[4] = 0;
    uStack_24 = 0;
    smc_copy_six_fields_from_struct(param_1->field_0x38,&auStack_38[0]);
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), auStack_38[0], 0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), auStack_38[1], 1);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), auStack_38[2], 2);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), auStack_38[3], 3);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), auStack_38[4], 4);
    iVar11 = 5;
    uVar7 = uStack_24;
LAB_104e8182:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, iVar11);
    break;
  case 0xff:
    /* Stock jump table 0x105c1b30[0xff] == 0x104e8df4 (uVar4 = 0; return 0),
     * restored after e94495f5 mistook signed-char 'case -1: break;' for dead.
     * Entries 0x0c..0xfe all jump to 0x104e8dfa (default: return 0x81). */
    break;
  default:
    goto LAB_104e8dfa;
  }
LAB_104e8df4:
  uVar4 = 0;
LAB_104e8dfa:
  return uVar4;
}
