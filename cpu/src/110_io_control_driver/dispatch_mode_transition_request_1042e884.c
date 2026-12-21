/* @k10d dispatch_mode_transition_request_1042e884 @ 0x1042e884
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "rtos_event_flag.h"
#include "event_ctx_subsys_mgr.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_mode_transition_request_1042e884(uint32_t *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  ushort uVar10;
  uint uVar5;
  uint32_t *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint32_t uVar11;
  /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    cls_105a6f84 aiStack_1c;
    uint8_t auStack_10[8];
  } frame_;
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (((!bVar2) && (cVar1 != '\0')) && (cVar1 != '\x01')) {
    return 0x84;
  }
  switch(cVar1) {
  case '\0':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar7 = *(int *)(iVar3 + 4);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    puVar6 = param_1 + 0x1d;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
    iVar3 = mode_ctrl_execute_action(iVar7,(int)puVar6,1,iVar3 != 0);
    if (iVar3 == 0) {
      return 0x82;
    }
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar6), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    return 0;
  case '\x01':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    puVar6 = (uint32_t *)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    build_status_word_from_flags((int)param_1,puVar6);
    break;
  case '\x02':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    copy_twelve_words((int)(param_1 + 2),iVar3);
    break;
  case '\x03':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 1) {
      invert_twelve_words_in_place((int)(param_1 + 2));
    }
    else if (iVar3 == 2) {
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      mask_fourteen_words_with_mask((int)(param_1 + 2),uVar4);
    }
    else if (iVar3 == 3) {
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      set_bits_in_four_structs((int)(param_1 + 2),uVar4);
    }
    else if (iVar3 == 4) {
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      add_scalar_to_four_ints((int)(param_1 + 2),iVar3);
    }
    else if (iVar3 == 5) {
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      subtract_scalar_from_four_ints((int)(param_1 + 2),iVar3);
    }
    iVar3 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    copy_48_bytes((int)(param_1 + 2),iVar3);
    break;
  case '\x04':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    puVar6 = param_1 + 0x12;
    uVar11 = camera_model_info_get_hw_rev((uint32_t)(puVar6));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    uVar4 = camera_model_info_get_rom_field_20((uint32_t)(puVar6));
    uVar5 = camera_model_info_get_model_id((uint32_t)(puVar6));
    uVar5 = uVar5 & 0xffff;
    iVar3 = 1;
    goto LAB_1042ead0;
  case '\x05':
    return 0x81;
  case '\x06':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar10 = camera_model_info_get_fw_major();
    uVar5 = camera_model_info_get_fw_minor((uint32_t)(param_1 + 0x12));
    iVar3 = 0;
    uVar4 = (uint)uVar10;
LAB_1042ead0:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4 << 0x10 | uVar5, iVar3);
    break;
  case '\a':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(&frame_.aiStack_1c));
    cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(param_1[0x18]),&frame_.aiStack_1c);
    uVar11 = cpucom_pkt_n_get_u32_0((CpucomPktN *)(uintptr_t)(&frame_.aiStack_1c));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(&frame_.aiStack_1c), 2);
    return 0;
  case '\b':
    puVar6 = (uint32_t *)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    iVar3 = serialize_object_fields_to_buffer((int)param_1,puVar6);
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), iVar3);
    break;
  case '\t':
    iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(2));
    iVar7 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(0xd));
    iVar8 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(0x15));
    cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(0xb));
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)frame_.auStack_10));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(param_1[0x18]),frame_.auStack_10);
    iVar9 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)frame_.auStack_10), 0);
    if (((((iVar9 == 7) || (iVar9 == 8)) || ((iVar9 == 9 || ((iVar9 == 10 || (iVar9 == 0xb)))))) ||
        (iVar9 == 0xc)) || (((iVar3 == 1 || (iVar7 == 1)) || (iVar8 == 1)))) {
      uVar11 = 0x82;
    }
    else {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
      iVar7 = *(int *)(iVar3 + 4);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      if (iVar3 == 1) {
        iVar3 = 4;
      }
      else if (iVar3 == 2) {
        iVar3 = 2;
      }
      else if (iVar3 == 3) {
        iVar3 = 1;
      }
      else {
        if (iVar3 != 4) {
          uVar11 = 0x83;
          goto LAB_1042eca0;
        }
        iVar3 = 0;
      }
      puVar6 = param_1 + 0x1d;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 2);
      iVar3 = dispatch_mode_transition_10430fa2(iVar7,(int)puVar6,2,iVar3);
      if (iVar3 == 0) {
        uVar11 = 0x82;
      }
      else {
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar6), 2, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
        uVar11 = 0;
      }
    }
LAB_1042eca0:
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)frame_.auStack_10), 2);
    return uVar11;
  default:
    return 0x81;
  }
  return 0;
}
