/*
 * ModeDispatchOps (7 lens/mode dispatch helpers from 254_, VA 0x104e80f4..0x104e8f7e)
 * Consolidated from 254_factory_screen (7 functions).
 * VA range: 0x104e80f4..0x104e8f7e.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_dispatch_ops.h"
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
#include "ae_metering_sensor_ops.h"
#include "ae_register_writer_ops.h"
#include "ae_metering_pipe_ops.h"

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

/* @k10d dispatch_mode_change_event_104e8e04 @ 0x104e8e04
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 254_factory_screen (unit names are model-proposed)
 * purpose:
 *   Processes a mode change event by updating a 4-entry configuration table and notifying a
 *   handler.
 * summary:
 *   Checks if a handler pointer at offset 0x180 is valid. Based on the event type in
 *   param_2, it populates a 4-entry structure at offset 0x3c using
 *   write_two_words_to_struct_10513bca with specific values (0xf, 0x13, 0x19, 0x13) and a
 *   variable fourth parameter. It then calls set_object_field_0x20 to pass this structure
 *   to the handler. Finally, it performs cleanup operations via eventflag_clr_flg and
 *   eventflag_wai_flg, and clears the handler pointer.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_change_event_104e8e04(cls_105c1610 *param_1,uint32_t param_2)

{
  bool bVar1;
  uint16_t uVar2;
  uint32_t *puVar3;
  uint16_t *puVar3_u16;
  
  bVar1 = false;
  if (param_1->field_0x180 == 0) {
    return;
  }
  switch(param_2) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
    uVar2 = 0;
    break;
  case 0xb:
    uVar2 = 3;
    break;
  case 0xc:
    puVar3_u16 = param_1->field_0x3c_u16;
    write_two_words_to_struct_10513bca(puVar3_u16,0,0xf,4);
    write_two_words_to_struct_10513bca(puVar3_u16,1,0x13,0);
    write_two_words_to_struct_10513bca(puVar3_u16,2,0x19,0);
    write_two_words_to_struct_10513bca(puVar3_u16,3,0x13,0);
    set_object_field_0x20(param_1->field_0x180,puVar3_u16);
    goto LAB_104e8ee8;
  default:
    goto LAB_104e8ee4;
  }
  puVar3_u16 = param_1->field_0x3c_u16;
  write_two_words_to_struct_10513bca(puVar3_u16,0,0xf,uVar2);
  write_two_words_to_struct_10513bca(puVar3_u16,1,0x13,0);
  write_two_words_to_struct_10513bca(puVar3_u16,2,0x19,0);
  write_two_words_to_struct_10513bca(puVar3_u16,3,0x13,0);
  set_object_field_0x20(param_1->field_0x180,puVar3_u16);
  bVar1 = true;
LAB_104e8ee4:
  if (bVar1) {
LAB_104e8ee8:
    puVar3 = &param_1->field_0x188;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x10);
    arw_call_two_helpers_on_object_10514cfa(param_1->field_0x2c,param_1->field_0x180);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x10, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x10);
    param_1->field_0x180 = 0;
  }
  return;
}

/* @k10d call_helper_with_offset_0x38_104e8f3c @ 0x104e8f3c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 254_factory_screen (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x38 of the input object and passes it to a helper
 *   function.
 * summary:
 *   The function dereferences the input parameter at offset 0x38 to retrieve a 32-bit
 *   value. It then calls check_three_status_flags with this retrieved value as its
 *   argument. The return value of the callee is returned directly by this function. The
 *   specific role of the object or the helper function is not determinable from the
 *   provided context.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_helper_with_offset_0x38_104e8f3c(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = smc_check_three_status_flags(*(uint32_t *)(param_1 + 0x38));
  return uVar1;
}

/* @k10d return_constant_0x1ff @ 0x104e8f4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 254_factory_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_0x1ff(uint32_t param_x0)

{
  return 0x1ff;
}

/* @k10d forward_field_and_param_104e8f54 @ 0x104e8f54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 254_factory_screen (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x38 of param_1 and forwards it with param_2 to a callee.
 * summary:
 *   This is a thin wrapper that dereferences the integer at param_1 + 0x38 and passes it as
 *   the first argument to read_structured_field_by_index along with param_2. It returns the
 *   callee's result directly. No other side effects or globals are touched.
 * @end */

__attribute__((noinline, noipa)) uint32_t forward_field_and_param_104e8f54(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = smc_read_field_by_index(*(int *)(param_1 + 0x38),param_2);
  return uVar1;
}

/* @k10d call_helper_with_offset_0x38_104e8f66 @ 0x104e8f66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 254_factory_screen (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x38 of param_1 and passes it to release_mode_entry_objects
 *   with constants 0xffffffff and 1.
 * summary:
 *   The function extracts a 32-bit value from the structure pointed to by param_1 at offset
 *   0x38. It calls release_mode_entry_objects with this extracted value as the first
 *   argument, followed by the constants 0xffffffff and 1. The return value of the callee is
 *   returned directly. The specific role of the structure and the callee is not
 *   determinable from the provided information.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_helper_with_offset_0x38_104e8f66(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = smc_release_mode_entries(*(uint32_t *)(param_1 + 0x38),0xffffffff,1);
  return uVar1;
}

/* @k10d initialize_mode_context @ 0x104e8f7e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 254_factory_screen (unit names are model-proposed)
 * purpose:
 *   Initializes a mode context object by copying settings and configuring UI elements based
 *   on the mode ID.
 * summary:
 *   The function validates the input object and waits for a state flag to reach 4. It then
 *   populates a sub-object (offset 0xab) with camera settings (AE, AF, etc.) using
 *   setting_get and field_setter. Based on param_3 (mode ID), it configures UI layout
 *   parameters via write_two_words_to_struct_10513bca and sets specific flags. Finally, it
 *   links the context to the parent object and initializes associated resources.
 * @end */

/* WARNING: Instruction at (ram,0x104e904a) overlaps instruction at (ram,0x104e9048)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_mode_context(int param_1,int *param_2,int param_3,int param_4)

{
  uint uVar1;
  uint32_t uVar2;
  uint16_t uVar3;
  uint8_t uVar4;
  int *piVar5;
  uint32_t *puVar6;
  void *pvVar7;
  int iVar8;
  
  if (*(int *)(param_1 + 0x180) != 0) {
    return 0x82;
  }
  if (param_2[7] != 4) {
    iVar8 = param_2[7];
    while (iVar8 != 4) {
      check_kernel_call_success_10459fea(0x32);
      iVar8 = param_2[7];
    }
  }
  *param_2 = param_1 + 4;
  piVar5 = param_2 + 0xab;
  field_setter((int)piVar5,0x51,0);
  field_setter((int)piVar5,0x53,0);
  field_setter((int)piVar5,0x52,0);
  if (param_4 != 0) {
    iVar8 = camera_settings_mgr_get_instance();
    pvVar7 = *(void **)(iVar8 + 8);
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar7));
    iVar8 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
    uVar1 = check_object_property_43(*(int *)(iVar8 + 0x74));
    if (uVar1 == 0) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x50);
      field_setter((int)piVar5,0x50,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x59);
      field_setter((int)piVar5,0x59,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x5a);
      field_setter((int)piVar5,0x5a,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x58);
      field_setter((int)piVar5,0x58,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x56);
      field_setter((int)piVar5,0x56,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x57);
      field_setter((int)piVar5,0x57,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x55);
      field_setter((int)piVar5,0x55,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0xc2);
      field_setter((int)piVar5,0xc2,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0xd);
      field_setter((int)piVar5,0xd,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0xe);
      field_setter((int)piVar5,0xe,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0xf);
      field_setter((int)piVar5,0xf,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x10);
      field_setter((int)piVar5,0x10,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x11);
      field_setter((int)piVar5,0x11,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x12);
      field_setter((int)piVar5,0x12,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13);
      field_setter((int)piVar5,0x13,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14);
      field_setter((int)piVar5,0x14,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x15);
      field_setter((int)piVar5,0x15,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x16);
      field_setter((int)piVar5,0x16,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x17);
      field_setter((int)piVar5,0x17,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x18);
      field_setter((int)piVar5,0x18,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x19);
      field_setter((int)piVar5,0x19,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x1a);
      field_setter((int)piVar5,0x1a,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x1b);
      field_setter((int)piVar5,0x1b,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x1c);
      field_setter((int)piVar5,0x1c,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x1d);
      field_setter((int)piVar5,0x1d,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x1e);
      field_setter((int)piVar5,0x1e,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x1f);
      field_setter((int)piVar5,0x1f,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x20);
      field_setter((int)piVar5,0x20,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x21);
      field_setter((int)piVar5,0x21,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x22);
      field_setter((int)piVar5,0x22,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x23);
      field_setter((int)piVar5,0x23,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x24);
      field_setter((int)piVar5,0x24,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x25);
      field_setter((int)piVar5,0x25,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x26);
      field_setter((int)piVar5,0x26,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x27);
      field_setter((int)piVar5,0x27,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x28);
      field_setter((int)piVar5,0x28,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x29);
      field_setter((int)piVar5,0x29,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x2a);
      field_setter((int)piVar5,0x2a,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x2c);
      field_setter((int)piVar5,0x2c,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x2d);
      field_setter((int)piVar5,0x2d,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x2f);
      field_setter((int)piVar5,0x2f,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x30);
      field_setter((int)piVar5,0x30,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x2b);
      field_setter((int)piVar5,0x2b,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x2e);
      field_setter((int)piVar5,0x2e,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x31);
      field_setter((int)piVar5,0x31,(char)uVar2);
      uVar3 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,0);
      write_two_byte_field((int)piVar5,0,0,uVar3);
      uVar3 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,2);
      write_two_byte_field((int)piVar5,0,2,uVar3);
      uVar3 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,3);
      write_two_byte_field((int)piVar5,0,3,uVar3);
      uVar3 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,1);
    }
    else {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x160);
      field_setter((int)piVar5,0x50,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x169);
      field_setter((int)piVar5,0x59,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x16a);
      field_setter((int)piVar5,0x5a,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x168);
      field_setter((int)piVar5,0x58,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x166);
      field_setter((int)piVar5,0x56,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x167);
      field_setter((int)piVar5,0x57,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x165);
      field_setter((int)piVar5,0x55,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0xc2);
      field_setter((int)piVar5,0xc2,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x135);
      field_setter((int)piVar5,0xd,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x136);
      field_setter((int)piVar5,0xe,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x137);
      field_setter((int)piVar5,0xf,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x138);
      field_setter((int)piVar5,0x10,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x139);
      field_setter((int)piVar5,0x11,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13a);
      field_setter((int)piVar5,0x12,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13b);
      field_setter((int)piVar5,0x13,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13c);
      field_setter((int)piVar5,0x14,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13d);
      field_setter((int)piVar5,0x15,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13e);
      field_setter((int)piVar5,0x16,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x13f);
      field_setter((int)piVar5,0x17,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x140);
      field_setter((int)piVar5,0x18,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x141);
      field_setter((int)piVar5,0x19,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x142);
      field_setter((int)piVar5,0x1a,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x143);
      field_setter((int)piVar5,0x1b,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x144);
      field_setter((int)piVar5,0x1c,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x145);
      field_setter((int)piVar5,0x1d,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x146);
      field_setter((int)piVar5,0x1e,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x147);
      field_setter((int)piVar5,0x1f,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x148);
      field_setter((int)piVar5,0x20,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x149);
      field_setter((int)piVar5,0x21,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14a);
      field_setter((int)piVar5,0x22,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14b);
      field_setter((int)piVar5,0x23,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14c);
      field_setter((int)piVar5,0x24,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14d);
      field_setter((int)piVar5,0x25,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14e);
      field_setter((int)piVar5,0x26,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x14f);
      field_setter((int)piVar5,0x27,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x150);
      field_setter((int)piVar5,0x28,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x151);
      field_setter((int)piVar5,0x29,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x152);
      field_setter((int)piVar5,0x2a,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x154);
      field_setter((int)piVar5,0x2c,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x155);
      field_setter((int)piVar5,0x2d,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x157);
      field_setter((int)piVar5,0x2f,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x158);
      field_setter((int)piVar5,0x30,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x153);
      field_setter((int)piVar5,0x2b,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x156);
      field_setter((int)piVar5,0x2e,(char)uVar2);
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0x159);
      field_setter((int)piVar5,0x31,(char)uVar2);
      uVar3 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,0,0);
      write_two_byte_field((int)piVar5,0,0,uVar3);
      uVar3 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,2,0);
      write_two_byte_field((int)piVar5,0,2,uVar3);
      uVar3 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,3,0);
      write_two_byte_field((int)piVar5,0,3,uVar3);
      uVar3 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)(pvVar7),0,1,0);
    }
    write_two_byte_field((int)piVar5,0,1,uVar3);
    iVar8 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar7),0xbb);
    if (iVar8 == 0) {
      field_setter((int)piVar5,0x11,7);
      field_setter((int)piVar5,0x12,7);
    }
  }
  switch(param_3) {
  case 0:
    field_setter((int)piVar5,0x51,1);
    field_setter((int)piVar5,0x54,0);
    pvVar7 = (void *)(param_1 + 0x3c);
    write_two_words_to_struct_10513bca(pvVar7,0,2,2);
    write_two_words_to_struct_10513bca(pvVar7,1,0xd,0);
    write_two_words_to_struct_10513bca(pvVar7,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,3,8,7);
    write_two_words_to_struct_10513bca(pvVar7,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,5,0xb,1);
    write_two_words_to_struct_10513bca(pvVar7,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,7,0xc,0);
    write_two_words_to_struct_10513bca(pvVar7,8,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,9,1,2);
    write_two_words_to_struct_10513bca(pvVar7,10,0x19,0);
    iVar8 = 0xb;
    break;
  case 1:
    field_setter((int)piVar5,0x51,1);
    field_setter((int)piVar5,0x54,1);
    pvVar7 = (void *)(param_1 + 0x3c);
    write_two_words_to_struct_10513bca(pvVar7,0,2,2);
    write_two_words_to_struct_10513bca(pvVar7,1,0xd,0);
    write_two_words_to_struct_10513bca(pvVar7,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,3,8,7);
    write_two_words_to_struct_10513bca(pvVar7,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,5,0xb,1);
    write_two_words_to_struct_10513bca(pvVar7,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,7,0xc,0);
    write_two_words_to_struct_10513bca(pvVar7,8,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,9,1,2);
    write_two_words_to_struct_10513bca(pvVar7,10,0x19,0);
    iVar8 = 0xb;
    break;
  case 2:
    goto code_r0x104e9e44;
  case 3:
    iVar8 = 0x52;
    goto LAB_104e9cb8;
  case 4:
    iVar8 = 0x52;
    goto LAB_104e9cc0;
  case 5:
    goto LAB_104e9cda;
  case 6:
    uVar4 = 1;
    goto LAB_104e9cc8;
  case 7:
    uVar4 = 2;
LAB_104e9cc8:
    field_setter((int)piVar5,0x52,uVar4);
LAB_104e9cda:
    iVar8 = 0x53;
LAB_104e9cb8:
    uVar4 = 1;
LAB_104e9cf6:
    field_setter((int)piVar5,iVar8,uVar4);
    goto LAB_104e9e46;
  case 8:
    goto LAB_104e9cf2;
  case 9:
    uVar4 = 1;
    goto LAB_104e9ce0;
  case 10:
    uVar4 = 2;
LAB_104e9ce0:
    field_setter((int)piVar5,0x52,uVar4);
LAB_104e9cf2:
    iVar8 = 0x53;
LAB_104e9cc0:
    uVar4 = 2;
    goto LAB_104e9cf6;
  case 0xb:
  case 0xc:
    pvVar7 = (void *)(param_1 + 0x3c);
    write_two_words_to_struct_10513bca(pvVar7,0,2,2);
    write_two_words_to_struct_10513bca(pvVar7,1,8,7);
    write_two_words_to_struct_10513bca(pvVar7,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,3,0xb,1);
    write_two_words_to_struct_10513bca(pvVar7,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,5,0xc,0);
    write_two_words_to_struct_10513bca(pvVar7,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,7,1,2);
    write_two_words_to_struct_10513bca(pvVar7,8,0x19,0);
    iVar8 = 9;
    break;
  default:
    goto code_r0x104e9e44;
  }
  write_two_words_to_struct_10513bca((uint16_t *)(param_1 + 0x3c),iVar8,0x13,0);
code_r0x104e9e44:
LAB_104e9e46:
  if ((((param_3 != 0xb) && (param_3 != 0xc)) && (param_3 != 0)) && (param_3 != 1)) {
    pvVar7 = (void *)(param_1 + 0x3c);
    write_two_words_to_struct_10513bca(pvVar7,0,2,2);
    write_two_words_to_struct_10513bca(pvVar7,1,8,7);
    write_two_words_to_struct_10513bca(pvVar7,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,3,0xb,1);
    write_two_words_to_struct_10513bca(pvVar7,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,5,0xc,0);
    write_two_words_to_struct_10513bca(pvVar7,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar7,7,1,2);
    write_two_words_to_struct_10513bca(pvVar7,8,0x19,0);
    write_two_words_to_struct_10513bca(pvVar7,9,0x13,0);
  }
  set_object_field_0x20((int)param_2,(char *)(param_1 + 0x3c));
  (((vtbl_entry*)(param_2[0x235]))[14].fn)((int)((vtbl_entry*)(param_2[0x235]))[14].adj + (int)param_2,4);
  (((vtbl_entry*)(param_2[0x235]))[10].fn)
            ((int)((vtbl_entry*)(param_2[0x235]))[10].adj + (int)param_2,param_2[0x15]);
  puVar6 = (uint32_t *)(param_1 + 0x188);
  *(int **)(param_1 + 0x180) = param_2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 0x10);
  arw_call_two_helpers_on_object_10514cfa(*(int *)(param_1 + 0x2c),(int)param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar6), 0x10, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 0x10);
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 0x10), (void *)(uintptr_t)param_3, 0x2);
  check_kernel_call_success_10459fea(0x64);
  return 0;
}

