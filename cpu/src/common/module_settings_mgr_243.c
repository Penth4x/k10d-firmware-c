#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "settings_handle_mgr.h"
#include "module_settings_mgr_243.h"
#include "cpucom_status_ctx.h"
#include "cpucom_cam_ctrl.h"
#include "camera_settings_store.h"
#include "settings_snapshot.h"
#include "rtos_event_flag.h"
#include "event_ctx_subsys_mgr.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "camera_settings_mgr.h"
#include "cpucom_channel_mgr.h"
#include "imaging_ctx_ops.h"
#include "core_descriptor_ops.h"

/* @k10d check_field_at_offset_0x18 @ 0x104d1ac2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x18 of param_1 and returns true if
 *   cpucom_status_ctx_get_field on it equals 1.
 * summary:
 *   The function dereferences param_1 + 0x18 to obtain a pointer, passes it with a second
 *   argument of 0 to cpucom_status_ctx_get_field, and returns a boolean indicating whether
 *   the callee's result is exactly 1. The role of cpucom_status_ctx_get_field and the
 *   meaning of the field at 0x18 are unknown, so the check is described mechanically.
 * @end */

bool check_field_at_offset_0x18(int param_1)

{
  int iVar1;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), 0);
  return iVar1 == 1;
}

/* @k10d cls_105b9e6c_delete @ 0x104d1c7c
 * name: verified (structural evidence: stores vtable 0x105b9e6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9e6c (vtable 0x105b9e6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9e6c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9e6c_delete(cls_105b9e6c *param_1, uint param_2)

{
  if (param_1 != (cls_105b9e6c *)0x0) {
    param_1->field_0x0 = 0x105b9e6c/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9e6c_new @ 0x104d1c32
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b9e6c; returns param_1)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9e6c (vtable 0x105b9e6c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b9e6c; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x104d1c4c) overlaps instruction at (ram,0x104d1c4a)
    */

uint32_t * cls_105b9e6c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0x18,0x19);
    *param_1 = 0x105b9e6c/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
  }
  return param_1;
}

/* @k10d dispatch_settings_change_command @ 0x104d1cfc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_settings_change_command(cls_105b9e6c *param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint32_t uVar5;
  uint uVar6;
  uint uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint *puVar10;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_24[1];
    uint8_t pad_0_[20];
    uint32_t uStack_c;
  } frame_;
  puVar10 = (uint *)frame_.auStack_24;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  uVar9 = 0x81;
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x14)));
  switch(uVar1) {
  case 0:
    uVar9 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar9 = build_settings_output_array((int)(param_1),(int *)(uVar9));
    goto LAB_104d1d82;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = set_setting_from_lookup((int)(param_1),(int)(uVar9),(uint8_t)(uVar8));
    break;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = return_constant_0x81((uint32_t)(param_1),(uint32_t)(uVar9));
    break;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = param_1->field_0xc;
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_ctrl_disp2f_01_b((CpucomCamCtrl *)(uintptr_t)(uVar8),uVar9);
    goto LAB_104d21a8;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = compute_and_store_setting_value_104d3af8((int)(param_1),(uint)(uVar9));
    break;
  case 5:
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    goto LAB_104d2224;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = param_1->field_0xc;
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_disp2f_0e((CpucomCamCtrl *)(uintptr_t)(uVar8),uVar9);
    goto joined_r0x104d21a6;
  case 8:
  case 9:
  case 10:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x23:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3a:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5c:
  case 0x5d:
  case 0x5e:
  case 0x5f:
  case 0x60:
  case 0x61:
  case 0x62:
  case 99:
    break;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    *puVar10 = uVar9;
    uVar9 = write_setting_entry_with_index((int)param_1,uVar6,uVar7 & 0xffff,uVar4 & 0xffff,*puVar10);
    break;
  case 0x10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = write_setting_by_index_and_value((int)(param_1),(uint)(uVar9));
    iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(3));
    if (iVar3 == 1) {
      uVar5 = param_1->field_0xc;
      uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_05((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar8);
      return uVar9;
    }
    break;
  case 0x11:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar9 = write_setting_pair_by_id((int)(param_1),(int)(uVar9),(uint)(uVar8),(uint)(uVar5));
    break;
  case 0x12:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = compute_and_store_setting_value_104d40cc((int)(param_1),(uint32_t)(uVar9),(uint)(uVar8));
    break;
  case 0x13:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = compute_and_store_setting_value_104d413a((int)(param_1),(uint32_t)(uVar9),(uint)(uVar8));
    break;
  case 0x14:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = compute_and_store_setting_value_104d41a8((int)(param_1),(uint32_t)(uVar9),(uint)(uVar8));
    break;
  case 0x15:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar9 = apply_three_setting_groups((int)(param_1),(uint)(uVar9),(uint)(uVar8),(uint)(uVar5));
    break;
  case 0x16:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = param_1->field_0xc;
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = cpucom_cam_ctrl_disp2f_02_ae((CpucomCamCtrl *)(uintptr_t)(uVar9),uVar6 & 0xffff,uVar7 & 0xffff);
    goto joined_r0x104d21a6;
  case 0x17:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = param_1->field_0xc;
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = cpucom_cam_ctrl_disp2f_03_ae((CpucomCamCtrl *)(uintptr_t)(uVar9),iVar3 != 0,uVar6 & 0xffff,uVar7 & 0xffff);
joined_r0x104d21a6:
    if (iVar3 == 0) {
      return 0x82;
    }
LAB_104d21a8:
    uVar9 = 0;
    break;
  case 0x18:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = compute_and_store_setting_value_104d39dc((int)(param_1),(short)(uVar6 & 0xffff),(int)(uVar7 & 0xffff));
    break;
  case 0x19:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = param_1->field_0xc;
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_ctrl_disp1f_27((CpucomCamCtrl *)(uintptr_t)(uVar8),uVar9);
LAB_104d2224:
    uVar9 = 0x81;
    break;
  case 0x1a:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = write_setting_pair_from_object((int)(param_1),(short)(uVar6 & 0xffff),(int)(uVar7 & 0xffff));
    break;
  case 0x1b:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = compute_and_store_setting_value_104d4284((int)(param_1),(uint)(uVar9));
    break;
  case 0x1c:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = compute_and_store_setting_value_104d3a8a((int)(param_1),(uint)(uVar9));
    break;
  case 0x1d:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = compute_and_store_setting_value_104d3e0a((int)(param_1),(uint)(uVar9));
    break;
  case 0x1e:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = write_setting_from_index((int)(param_1),(int)(uVar9),(uint)(uVar8));
    break;
  case 0x1f:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = compute_and_store_setting_value_104d4216((int)(param_1),(uint32_t)(uVar9),(uint)(uVar8));
    break;
  case 0x20:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = set_mode_dependent_setting_104d42f2((int)(param_1),(int)(uVar9),(uint)(uVar8));
    break;
  case 0x21:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = compute_and_set_setting_value((int)(param_1),(int)(uVar9),(uint)(uVar8));
    break;
  case 0x22:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = set_mode_dependent_setting_104d451a((int)(param_1),(int)(uVar9),(uint)(uVar8));
    break;
  case 0x24:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = set_setting_by_index_and_flag((int)(param_1),(int)(uVar9),(uint16_t)(uVar8));
    break;
  case 0x32:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar9 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar9 = write_exposure_settings_block((int)(param_1),(int *)(uVar9));
    break;
  case 0x33:
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    frame_.uStack_c = 0;
    uVar8 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar9 = query_exposure_status_block((int)(param_1),(int)(uVar9),(uint32_t *)(&frame_.uStack_c),(int *)(uVar8));
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), frame_.uStack_c);
    return uVar9;
  case 100:
    uVar9 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar9 = build_mode_settings_snapshot_104d25d0((int)(param_1),(int *)(uVar9));
LAB_104d1d82:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar9);
    goto LAB_104d21a8;
  default:
  }
  return uVar9;
}

/* @k10d dispatch_settings_command @ 0x104d1070
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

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

/* @k10d dispatch_two_ops_on_subobject @ 0x104d1bda
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a condition on param_1 and, if true, calls two helpers on the pointer at
 *   param_1+8 with param_2, returning 0 or 0x82.
 * summary:
 *   Calls check_field_at_offset_0x18(param_1) as a gate. When the gate is true, it
 *   dereferences the field at offset 8 of param_1 and passes that pointer plus param_2 to
 *   camera_settings_store_set_header_magic and camera_settings_store_set_footer_magic in sequence,
 *   then returns 0. When the gate is false, it skips both helper calls and returns 0x82.
 *   The callee roles are unknown, so the specific subsystem cannot be determined.
 * @end */

uint32_t dispatch_two_ops_on_subobject(int param_1,uint32_t param_2)

{
  bool bVar2;
  uint32_t uVar1;
  
  bVar2 = check_field_at_offset_0x18(param_1);
  if (bVar2) {
    camera_settings_store_set_header_magic((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 8)),param_2);
    camera_settings_store_set_footer_magic((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 8)),param_2);
    uVar1 = 0;
  }
  else {
    uVar1 = 0x82;
  }
  return uVar1;
}

/* @k10d free_object_if_flag_set_104d1c10 @ 0x104d1c10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104d1c10(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x105b9bc0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d populate_struct_from_three_getters @ 0x104d1cb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

uint32_t populate_struct_from_three_getters(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 8);
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 4);
  iVar1 = camera_settings_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x14) = *(uint32_t *)(iVar1 + 4);
  return 1;
}

/* @k10d read_setting_from_object @ 0x104d1b9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and reads a specific setting value into
 *   an output pointer.
 * summary:
 *   The function takes an object pointer, a setting ID, and an output pointer. It calls an
 *   unknown function on the object's field at offset 8 to determine if a refresh is
 *   required. If true, it calls settings_refresh_working_copy to update the local copy.
 *   Finally, it calls setting_get to retrieve the value for the given ID and stores it in
 *   the output parameter.
 * @end */

uint32_t read_setting_from_object(int param_1,int param_2,uint32_t *param_3)

{
  bool bVar2;
  uint32_t uVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 8)));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 8)));
  }
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),param_2);
  *param_3 = uVar1;
  return 0;
}

/* @k10d return_constant_0x82 @ 0x104d0e50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_0x82(void)

{
  return 0x82;
}

/* @k10d return_constant_0x83 @ 0x104d0f8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_0x83(void)

{
  return 0x83;
}

/* @k10d return_zero_stub_104d105a @ 0x104d105a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_104d105a(void)

{
  return 0;
}

/* @k10d thunk_FUN_104d105a_104d0e00 @ 0x104d0e00
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed return_zero_thunk)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant zero with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 0. It performs no
 *   memory access, calls no other functions, and modifies no state. It is a trivial stub or
 *   placeholder.
 * @end */

uint32_t thunk_FUN_104d105a_104d0e00(void)

{
  return 0;
}

/* @k10d thunk_FUN_104d105a_104d0e24 @ 0x104d0e24
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed return_zero_thunk)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant zero with no side effects.
 * summary:
 *   The function contains a single return statement that yields 0. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is a trivial stub or
 *   placeholder.
 * @end */

uint32_t thunk_FUN_104d105a_104d0e24(void)

{
  return 0;
}

/* @k10d thunk_FUN_104d105a_104d0e48 @ 0x104d0e48
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed return_zero_thunk)
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant zero with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 0. It performs no
 *   memory access, calls no other functions, and modifies no state. It is a trivial stub or
 *   placeholder.
 * @end */

uint32_t thunk_FUN_104d105a_104d0e48(void)

{
  return 0;
}

/* @k10d validate_and_set_setting @ 0x104d1ae0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */

uint32_t validate_and_set_setting(int param_1,int param_2,uint param_3)

{
  bool bVar2;
  bool bVar3;
  int iVar1;
  
  bVar2 = check_field_at_offset_0x18(param_1);
  if (!bVar2) {
    return 0x82;
  }
  bVar3 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 8)));
  bVar2 = false;
  if (bVar3) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 8)));
  }
  if ((param_2 < 0xb1) || (0xd7 < param_2)) {
    if ((param_2 < 0xd9) || (0xff < param_2)) {
      if (((param_2 < 0x101) || (0x127 < param_2)) ||
         (iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),0x100), iVar1 == 1)) goto LAB_104d1b7e;
    }
    else {
      iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),0xd8);
      if (iVar1 == 1) {
        bVar2 = true;
      }
    }
  }
  else {
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),0xb0);
    if (iVar1 == 1) {
      bVar2 = true;
    }
  }
  if (!bVar2) {
    return 0x82;
  }
LAB_104d1b7e:
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 8)),param_2,param_3 & 0xff);
  return 0;
}
