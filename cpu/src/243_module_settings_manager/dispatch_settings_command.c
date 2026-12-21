/* @k10d dispatch_settings_command @ 0x104d1070
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "event_ctx_subsys_mgr.h"
#include "camera_settings_store.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_settings_command(cls_105b9bd0 *param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  ushort uVar6;
  bool bVar7;
  uint32_t uVar5;
  int iVar8;
  uint32_t uVar9;
  void *pvVar10;
  uint32_t *puVar11;
  uint32_t auStack_64[1];
  
  puVar11 = (uint32_t *)auStack_64;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x18)), (int)(1));
  bVar7 = false;
  if ((iVar2 == 2) || (iVar2 == 3)) {
    bVar7 = true;
  }
  if (!bVar7) {
    return 0x84;
  }
  switch(uVar1) {
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar2 = *(int *)(iVar2 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x10), 1);
    iVar2 = set_mode_flag_and_update_ctrl(iVar2,(int)&param_1->field_0x10,1,5);
    goto joined_r0x104d11fe;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar2 = *(int *)(iVar2 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x10), 1);
    iVar2 = set_mode_flag_and_update_ctrl(iVar2,(int)&param_1->field_0x10,1,6);
    goto joined_r0x104d11fe;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar2 = *(int *)(iVar2 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x10), 1);
    iVar2 = set_mode_flag_and_update_ctrl(iVar2,(int)&param_1->field_0x10,1,7);
    goto joined_r0x104d11fe;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar2 = *(int *)(iVar2 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x10), 1);
    iVar2 = set_mode_flag_and_update_ctrl(iVar2,(int)&param_1->field_0x10,1,8);
joined_r0x104d11fe:
    if (iVar2 == 0) {
      return 0x82;
    }
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)(&param_1->field_0x10), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    return 0;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = dispatch_two_ops_on_subobject((int)(param_1),(uint32_t)(iVar2 != 0));
    return uVar5;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    bVar7 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar7) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    iVar2 = camera_settings_store_is_block_valid((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
    uVar4 = (uint)(iVar2 != 0);
    iVar2 = 0;
    goto LAB_104d1296;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    camera_settings_store_export_master_blocks((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int *)(uVar5));
    break;
  case 8:
    bVar7 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar7) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    piVar3 = (int *)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar5 = camera_settings_store_import_master_blocks((CameraSettingsStore *)(uintptr_t)((int)pvVar10),piVar3);
    goto LAB_104d130e;
  case 9:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    bVar7 = check_field_at_offset_0x18((int)param_1);
    if (!bVar7) {
      return 0x82;
    }
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    camera_settings_store_set_file_num((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint16_t)(uVar4 & 0xffff));
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint32_t)(uVar5),(int)(0));
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint32_t)(uVar5),(int)(0));
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint32_t)(uVar5),(int)(0));
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint32_t)(uVar5),(int)(1));
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
    camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint32_t)(uVar5),(int)(1));
    pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(uint32_t)(uVar5),(int)(1));
    return 0;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    bVar7 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar7) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    uVar5 = camera_settings_store_get_file_num((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar5, 0);
    uVar5 = camera_settings_store_get_slot_field_a((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar5, 1);
    uVar5 = camera_settings_store_get_slot_field_b((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar5, 2);
    uVar5 = camera_settings_store_get_slot_field_c((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar5, 3);
    uVar5 = camera_settings_store_get_slot_field_a((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),1);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar5, 4);
    uVar5 = camera_settings_store_get_slot_field_b((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),1);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar5, 5);
    uVar4 = camera_settings_store_get_slot_field_c((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),1);
    iVar2 = 6;
    goto LAB_104d1296;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    bVar7 = check_field_at_offset_0x18((int)param_1);
    if (!bVar7) {
      return 0x82;
    }
    switch(uVar5) {
    case 0:
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar10),iVar2,0,(short)uVar5);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
      camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar10),iVar2,1,(short)uVar5);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar10),iVar2,2,(short)uVar5);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
      camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar10),iVar2,3,(short)uVar5);
      return 0x81;
    case 1:
    case 2:
      goto switchD_104d181a_caseD_1;
    case 3:
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      *puVar11 = 0;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,0,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
      *puVar11 = 0;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,1,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      *puVar11 = 0;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,2,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
      *puVar11 = 0;
      break;
    case 4:
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      *puVar11 = 1;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,0,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
      *puVar11 = 1;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,1,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      *puVar11 = 1;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,2,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
      *puVar11 = 1;
      break;
    case 5:
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      *puVar11 = 2;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,0,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
      *puVar11 = 2;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,1,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
      *puVar11 = 2;
      camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,2,uVar4 & 0xffff,*puVar11);
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
      *puVar11 = 2;
      break;
    default:
      return 0x83;
    }
    camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar10),iVar2,3,uVar4 & 0xffff,*puVar11);
    return 0x81;
  case 0xc:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    switch(uVar5) {
    case 0:
      uVar6 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(0));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 0);
      uVar6 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(1));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 1);
      uVar6 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(2));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 2);
      uVar6 = camera_settings_store_get_table38_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(3));
      goto LAB_104d19d0;
    case 1:
    case 2:
      goto switchD_104d181a_caseD_1;
    case 3:
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(0),(int)(0));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 0);
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(1),(int)(0));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 1);
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(2),(int)(0));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 2);
      iVar8 = 0;
      break;
    case 4:
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(0),(int)(1));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 0);
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(1),(int)(1));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 1);
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(2),(int)(1));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 2);
      iVar8 = 1;
      break;
    case 5:
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(0),(int)(2));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 0);
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(1),(int)(2));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 1);
      uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(2),(int)(2));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 2);
      iVar8 = 2;
      break;
    default:
      return 0x83;
    }
    uVar6 = camera_settings_store_get_bank_table_u16((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)),(int)(iVar2),(int)(3),(int)(iVar8));
LAB_104d19d0:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)uVar6, 3);
    return 0x81;
  case 0xd:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    bVar7 = check_field_at_offset_0x18((int)param_1);
    if (!bVar7) {
      return 0x82;
    }
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_fill_pattern_word_105208c6((uint32_t *)(param_1->field_0x1c),(int)(iVar2 != 0));
    write_magic_to_offset_0x104(param_1->field_0x1c,iVar2 != 0);
    break;
  case 0xe:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar2 = check_magic_word_pair((int *)(param_1->field_0x1c));
    uVar4 = (uint)(iVar2 != 0);
    iVar2 = 0;
LAB_104d1296:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4, iVar2);
    break;
  case 0xf:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    bVar7 = check_field_at_offset_0x18((int)param_1);
    if (!bVar7) {
      return 0x82;
    }
    uVar9 = param_1->field_0x1c;
    uVar5 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    copy_64_bytes_from_words(uVar9,uVar5);
    break;
  case 0x10:
    uVar9 = param_1->field_0x1c;
    uVar5 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar5 = expand_bytes_to_words(uVar9,uVar5);
LAB_104d130e:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar5);
    break;
  default:
switchD_104d181a_caseD_1:
    return 0x81;
  }
  return 0;
}
