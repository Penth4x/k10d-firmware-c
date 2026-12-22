/*
 * ShootingCtrlOpsA (38 shooting control helpers from 256_, VA 0x104efd0c..0x104f1371)
 * Consolidated from 256_debug_menu_settings (38 functions).
 * VA range: 0x104efd0c..0x104f0f28.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_ctrl_ops_a.h"
#include "cpucom_cam_ctrl.h"
#include "cpucom_status_ctx.h"
#include "camera_settings_store.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"
#include "shooting_ctrl_ops_b.h"

/* @k10d store_param_and_call_helper @ 0x104efd0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Stores param_2 at offset 0x42 of the object and calls a helper with the object field at
 *   0x20.
 * summary:
 *   The function takes an object pointer (param_1) and two values. It calls
 *   dispatch_context_request, passing the 4-byte value at offset 0x20 of the object, the
 *   constant 2, and the two input parameters. It then stores the low byte of param_2 at
 *   offset 0x42 of the object. The specific role of the object and the helper is not
 *   determinable from the provided information.
 * @end */

__attribute__((noinline, noipa)) void store_param_and_call_helper(int param_1,uint32_t param_2,uint32_t param_3)

{
  cpucom_cam_ctrl_dispatch_ctx_req((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),2,param_2,param_3);
  *(char *)(param_1 + 0x42) = (char)param_2;
  return;
}

/* @k10d FUN_104efd30 @ 0x104efd30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 256_debug_menu_settings (address-natural: after store_param_and_call_helper 0x104efd0c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_104efd30(int param_1)

{
  return *(uint8_t *)(param_1 + 0x42);
}

/* @k10d call_helper_with_offset_and_flag_104efd36 @ 0x104efd36
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a value from param_1+0x10, constant 0x16, and a boolean derived
 *   from param_2.
 * summary:
 *   The function reads a 32-bit value from the memory location at param_1 + 0x10 and passes
 *   it as the first argument to cpucom_status_ctx_set_field. It also passes the constant 0x16
 *   and a boolean (true if param_2 is non-zero) as the second and third arguments,
 *   respectively. No other operations or side effects are visible in this function.
 * @end */

void call_helper_with_offset_and_flag_104efd36(int param_1,int param_2)

{
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int)(0x16),(uint)(param_2 != 0));
  return;
}

/* @k10d set_setting_and_notify_object @ 0x104efd52
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a setting value to a struct field and forwards the value to an object at offset
 *   0x20.
 * summary:
 *   The function calls setting_set to store param_2 into the settings block at the index
 *   given by *(param_1+0xc), using 0x60 as the setting ID. It then passes the object
 *   pointer at *(param_1+0x20) and param_2 to send_command_with_timeout_104b87e8, and
 *   passes the same object pointer and a boolean (param_2 != 0) to
 *   dispatch_event_with_lock_104b876e. The role of the object at offset 0x20 and the
 *   specific setting 0x60 are not determinable from the pseudocode alone.
 * @end */

void set_setting_and_notify_object(int param_1,int param_2)

{
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x60,param_2);
  cpucom_cam_ctrl_disp2f_0d((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2);
  cpucom_cam_ctrl_disp2f_0c((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2 != 0);
  return;
}

/* @k10d update_three_settings_by_mode @ 0x104efd92
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes three values based on param_3 and writes them to settings block at param_1+0xc
 *   using mode-dependent IDs.
 * summary:
 *   The function conditionally calls map_mode_index_to_group,
 *   map_even_index_to_odd_104f0610, or map_index_to_next_value based on param_3 to derive
 *   three values. It queries check_object_property_43 to select between two sets of setting
 *   IDs (4/10/7 vs 300/0x132/0x12f) and writes the computed values via setting_set.
 *   Finally, it calls send_command_with_payload with a pointer from param_1+0x20.
 * @end */

void update_three_settings_by_mode(int param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint uVar4;
  
  uVar1 = param_2;
  if (param_3 != 0) {
    uVar1 = map_mode_index_to_group(param_1,param_2);
  }
  uVar2 = param_2;
  if (param_3 == 2) {
    uVar2 = map_even_index_to_odd_104f0610(param_1,param_2);
  }
  uVar3 = param_2;
  if (param_3 == 1) {
    uVar3 = map_index_to_next_value(param_1,param_2);
  }
  uVar4 = check_object_property_43(param_1);
  if (uVar4 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),4,uVar1);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),10,uVar2);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),7,uVar3);
  }
  else {
    uVar4 = check_object_property_43(param_1);
    if (uVar4 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),300,uVar1);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x132,uVar2);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x12f,uVar3);
    }
  }
  cpucom_cam_ctrl_disp1f_02_payload((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2,1);
  return;
}

/* @k10d get_mode_dependent_setting_104efe82 @ 0x104efe82
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects and returns a setting ID based on a mode flag and parameter index.
 * summary:
 *   Refreshes the settings working copy, then calls check_object_property_43 to determine a
 *   mode state. Based on that state and param_2 (0, 1, or 2), it selects a specific setting
 *   ID (e.g., 4, 10, 7 or 300, 306, 303). Finally, it retrieves and returns the value of
 *   that setting from the working copy via setting_get.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_mode_dependent_setting_104efe82(int param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  uVar1 = check_object_property_43(param_1);
  iVar3 = 0;
  if (uVar1 == 0) {
    if (param_2 == 0) {
      iVar3 = 4;
    }
    else if (param_2 == 1) {
      iVar3 = 10;
    }
    else if (param_2 == 2) {
      iVar3 = 7;
    }
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      if (param_2 == 0) {
        iVar3 = 300;
      }
      else if (param_2 == 1) {
        iVar3 = 0x132;
      }
      else if (param_2 == 2) {
        iVar3 = 0x12f;
      }
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d compute_exposure_params @ 0x104eff00
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Derives exposure-related values from object state and calls a helper to process them.
 * summary:
 *   The function initializes a temporary object (cls_105a6d8c) and queries it via virtual
 *   method slot 2. Depending on param_2, it either re-queries the same object or
 *   initializes a second object (cls_105a6abc) and queries its slot 2. It then gathers four
 *   additional values from param_1 and a global state function, passes them to
 *   lookup_two_byte_table_entry_1045a6c0, and finally calls map_iso_to_index with the
 *   result. The pattern of querying multiple state objects and combining them suggests a
 *   calculation or state update routine, likely related to exposure or metering given the
 *   camera context, but the specific subsystem is not definitively proven by the callees
 *   alone.
 * @end */

uint32_t compute_exposure_params(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  uint16_t uVar6;
  uint8_t *puVar7;
  uint8_t auStack_54 [4];
  cls_105a6d8c acStack_38 [7];
  cls_105a6abc acStack_1c [5];
  
  puVar7 = auStack_54;
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_38));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_38);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_38), 0);
  if (param_2 == 0) {
    uVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_38), 0x30);
  }
  else {
    cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
    cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
    uVar2 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),2);
    cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  }
  uVar3 = get_or_init_heap_block();
  iVar4 = classify_state_by_two_checks(param_1);
  iVar5 = get_setting_0xb2(param_1);
  puVar7[3] = (char)iVar1;
  uVar6 = lookup_two_byte_table_entry_1045a6c0(uVar3,uVar2 & 0xff,iVar4,iVar5,puVar7[3]);
  uVar3 = map_iso_to_index(param_1,uVar6);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_38), 2);
  return uVar3;
}

/* @k10d compute_value_from_object_state @ 0x104effda
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes a byte value from param_1 state, either via a temporary cls_105a6d8c object or
 *   a direct helper call.
 * summary:
 *   If param_2 is 0, it instantiates a cls_105a6d8c object, calls virtual slot 3 with 0x2a,
 *   and if successful, retrieves two values via virtual slot 2 (indices 0 and 0xb). It then
 *   calls get_or_init_heap_block, classify_state_by_two_checks, and get_setting_0xb2 on
 *   param_1, and finally calls lookup_two_byte_table_entry_1045a74a with these values to
 *   produce the result. If param_2 is non-zero, it calls classify_state_by_two_checks and
 *   then get_mode_dependent_setting_104efe82 with param_1 and the result of
 *   classify_state_by_two_checks. The function returns the computed byte value in uVar6.
 * @end */

uint compute_value_from_object_state(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  uint uVar6;
  uint8_t *puVar7;
  uint8_t auStack_40 [4];
  cls_105a6d8c acStack_24 [7];
  
  puVar7 = auStack_40;
  uVar6 = 0;
  if (param_2 == 0) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
    cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
    iVar1 = cpucom_body_status_has_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2a);
    if (iVar1 == 0) {
      iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
      uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xb);
      uVar2 = get_or_init_heap_block();
      iVar3 = classify_state_by_two_checks(param_1);
      iVar4 = get_setting_0xb2(param_1);
      puVar7[3] = (char)iVar1;
      uVar5 = lookup_two_byte_table_entry_1045a74a(uVar2,uVar6 & 0xff,iVar3,iVar4,puVar7[3]);
      uVar6 = uVar5 & 0xff;
    }
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  }
  else {
    iVar1 = classify_state_by_two_checks(param_1);
    uVar6 = get_mode_dependent_setting_104efe82(param_1,iVar1);
  }
  return uVar6;
}

/* @k10d update_six_settings_from_calcs @ 0x104f0090
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes six values from parameters, adjusts two based on equality checks, and writes
 *   them to settings via setting_set.
 * summary:
 *   The function calls six helper functions (normalize_mode_index,
 *   map_even_index_to_odd_104f063e, adjust_index_value, map_mode_index_to_group,
 *   map_even_index_to_odd_104f0610, map_index_to_next_value) to derive values. It
 *   conditionally decrements two of these values by 4 or 2 (masked to 8 bits) if they match
 *   other computed values. It then checks check_object_property_43 to select between two
 *   sets of setting indices (0x6, 0xc, 0x9, 0x5, 0xb, 0x8 vs 0x12e, 0x134, 0x131, 0x12d,
 *   0x133, 0x130) and writes the computed values using setting_set. Finally, it calls
 *   send_two_mmio_commands with the object pointer at offset 0x20 and the original
 *   parameters.
 * @end */

void update_six_settings_from_calcs(int param_1, uint32_t param_2, uint32_t param_3, uint32_t param_x3)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  uint32_t uVar6;
  uint uVar7;
  
  uVar1 = normalize_mode_index((uint32_t)param_1, (uint32_t)param_2);
  uVar2 = map_even_index_to_odd_104f063e(param_1,param_2);
  uVar3 = adjust_index_value(param_1,param_2);
  uVar4 = map_mode_index_to_group(param_1,param_3);
  uVar5 = map_even_index_to_odd_104f0610(param_1,param_3);
  uVar6 = map_index_to_next_value(param_1,param_3);
  if (uVar1 == uVar4) {
    uVar1 = uVar1 - 4 & 0xff;
  }
  if (uVar2 == uVar5) {
    uVar2 = uVar2 - 2 & 0xff;
  }
  uVar7 = check_object_property_43(param_1);
  if (uVar7 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),6,uVar4);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc,uVar5);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),9,uVar6);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),5,uVar1);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xb,uVar2);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),8,uVar3);
  }
  else {
    uVar7 = check_object_property_43(param_1);
    if (uVar7 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x12e,uVar4);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x134,uVar5);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x131,uVar6);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x12d,uVar1);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x133,uVar2);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x130,uVar3);
    }
  }
  cpucom_cam_ctrl_disp1f_10_11((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2,param_3,1);
  return;
}

/* @k10d get_setting_by_mode_index_104f01e2 @ 0x104f01e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_by_mode_index_104f01e2(int param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    if (param_2 == 0) {
      iVar3 = 6;
    }
    else if (param_2 == 1) {
      iVar3 = 0xc;
    }
    else if (param_2 == 2) {
      iVar3 = 9;
    }
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      if (param_2 == 0) {
        iVar3 = 0x12e;
      }
      else if (param_2 == 1) {
        iVar3 = 0x134;
      }
      else if (param_2 == 2) {
        iVar3 = 0x131;
      }
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d get_mode_dependent_setting_104f0252 @ 0x104f0252
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a setting ID based on a state flag and index, then reads that setting from the
 *   working copy.
 * summary:
 *   Calls check_object_property_43 twice to determine a state (0 or non-zero). Based on
 *   this state and param_2 (0, 1, or 2), it selects one of six specific setting IDs (5,
 *   0xb, 8, 0x12d, 0x133, 0x130). It then calls setting_get with the object ID at
 *   param_1+0xc and the selected ID, returning the result.
 * @end */

uint32_t get_mode_dependent_setting_104f0252(int param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    if (param_2 == 0) {
      iVar3 = 5;
    }
    else if (param_2 == 1) {
      iVar3 = 0xb;
    }
    else if (param_2 == 2) {
      iVar3 = 8;
    }
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      if (param_2 == 0) {
        iVar3 = 0x12d;
      }
      else if (param_2 == 1) {
        iVar3 = 0x133;
      }
      else if (param_2 == 2) {
        iVar3 = 0x130;
      }
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d lookup_shutter_speed_value @ 0x104f02c2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Maps an index (0-25) to a corresponding shutter speed or exposure value constant.
 * summary:
 *   The function takes two parameters, ignoring the first, and uses the second as an index
 *   into a switch statement. It returns a specific integer value for each case from 0 to
 *   0x19 (25). The returned values (e.g., 0x32, 0x40, 0x46, 0x50, 100, 0x7d, 0x8c, 0xa0,
 *   200) appear to represent encoded shutter speeds or exposure steps, likely in units of
 *   1/1000th of a second or similar internal representation. No callees are present, and
 *   the role is inferred from the pattern of returned constants typical of camera exposure
 *   tables.
 * @end */

uint32_t lookup_shutter_speed_value(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 0x32;
    break;
  case 2:
    uVar1 = 0x40;
    break;
  case 3:
    uVar1 = 0x46;
    break;
  case 4:
    uVar1 = 0x50;
    break;
  case 5:
    uVar1 = 100;
    break;
  case 6:
    uVar1 = 0x7d;
    break;
  case 7:
    uVar1 = 0x8c;
    break;
  case 8:
    uVar1 = 0xa0;
    break;
  case 9:
    uVar1 = 200;
    break;
  case 10:
    uVar1 = 0xfa;
    break;
  case 0xb:
    uVar1 = 0x118;
    break;
  case 0xc:
    uVar1 = 0x140;
    break;
  case 0xd:
    uVar1 = 400;
    break;
  case 0xe:
    uVar1 = 500;
    break;
  case 0xf:
    uVar1 = 0x230;
    break;
  case 0x10:
    uVar1 = 0x280;
    break;
  case 0x11:
    uVar1 = 800;
    break;
  case 0x12:
    uVar1 = 1000;
    break;
  case 0x13:
    uVar1 = 0x44c;
    break;
  case 0x14:
    uVar1 = 0x4e2;
    break;
  case 0x15:
    uVar1 = 0x640;
    break;
  case 0x16:
    uVar1 = 2000;
    break;
  case 0x17:
    uVar1 = 0x898;
    break;
  case 0x18:
    uVar1 = 0x9c4;
    break;
  case 0x19:
    uVar1 = 0xc80;
  default:
    break;
  }
  return uVar1;
}

/* @k10d map_iso_to_index @ 0x104f035c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104f036c) overlaps instruction at (ram,0x104f036a)
    */

__attribute__((noinline, noipa)) uint32_t map_iso_to_index(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0x140) {
    uVar1 = 0xc;
  }
  else {
    uVar1 = 0;
    if (param_2 < 0x141) {
      if (param_2 == 100) {
        uVar1 = 5;
      }
      else if (param_2 < 0x65) {
        if (param_2 == 0x40) {
          uVar1 = 2;
        }
        else if (param_2 < 0x41) {
          if (param_2 == 0) {
            uVar1 = 0;
          }
          else if (param_2 == 0x32) {
            uVar1 = 1;
          }
        }
        else if (param_2 == 0x46) {
          uVar1 = 3;
        }
        else if (param_2 == 0x50) {
          uVar1 = 4;
        }
      }
      else if (param_2 == 0xa0) {
        uVar1 = 8;
      }
      else if (param_2 < 0xa1) {
        if (param_2 == 0x7d) {
          uVar1 = 6;
        }
        else if (param_2 == 0x8c) {
          uVar1 = 7;
        }
      }
      else if (param_2 == 200) {
        uVar1 = 9;
      }
      else if (param_2 == 0xfa) {
        uVar1 = 10;
      }
      else if (param_2 == 0x118) {
        uVar1 = 0xb;
      }
    }
    else if (param_2 == 0x44c) {
      uVar1 = 0x13;
    }
    else if (param_2 < 0x44d) {
      if (param_2 == 0x230) {
        uVar1 = 0xf;
      }
      else if (param_2 < 0x231) {
        if (param_2 == 400) {
          uVar1 = 0xd;
        }
        else if (param_2 == 500) {
          uVar1 = 0xe;
        }
      }
      else if (param_2 == 0x280) {
        uVar1 = 0x10;
      }
      else if (param_2 == 800) {
        uVar1 = 0x11;
      }
      else if (param_2 == 1000) {
        uVar1 = 0x12;
      }
    }
    else if (param_2 == 2000) {
      uVar1 = 0x16;
    }
    else if (param_2 < 0x7d1) {
      if (param_2 == 0x4e2) {
        uVar1 = 0x14;
      }
      else if (param_2 == 0x640) {
        uVar1 = 0x15;
      }
    }
    else if (param_2 == 0x898) {
      uVar1 = 0x17;
    }
    else if (param_2 == 0x9c4) {
      uVar1 = 0x18;
    }
    else if (param_2 == 0xc80) {
      uVar1 = 0x19;
    }
  }
  return uVar1;
}

/* @k10d select_string_by_index_and_copy @ 0x104f04be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a string pointer from a table based on param_2 and passes it to a helper with
 *   two additional pointers.
 * summary:
 *   The function uses a switch statement on param_2 to select one of 26 distinct string
 *   pointers located in the 0x105c2ed8-0x105c2f5c range. It then calls
 *   format_string_to_buffer_10545140 with a fixed SDRAM address (0x80010cac), the selected
 *   string pointer, and the two input pointer arguments param_3 and param_4. The function
 *   returns the fixed SDRAM address 0x80010cac.
 * @end */

uint32_t select_string_by_index_and_copy(uint32_t param_1,uint32_t param_2,void *param_3,void *param_4)

{
  char *pcVar1;
  
  switch(param_2) {
  case 0:
    pcVar1 = &DAT_105c2ed8/*ROM*/;
    break;
  case 1:
    pcVar1 = (char *)0x105c2ee0/*ROM*/;
    break;
  case 2:
    pcVar1 = (char *)0x105c2ee4/*ROM*/;
    break;
  case 3:
    pcVar1 = (char *)0x105c2ee8/*ROM*/;
    break;
  case 4:
    pcVar1 = (char *)0x105c2eec/*ROM*/;
    break;
  case 5:
    pcVar1 = (char *)0x105c2ef0/*ROM*/;
    break;
  case 6:
    pcVar1 = (char *)0x105c2ef4/*ROM*/;
    break;
  case 7:
    pcVar1 = (char *)0x105c2ef8/*ROM*/;
    break;
  case 8:
    pcVar1 = (char *)0x105c2efc/*ROM*/;
    break;
  case 9:
    pcVar1 = (char *)0x105c2f00/*ROM*/;
    break;
  case 10:
    pcVar1 = (char *)0x105c2f04/*ROM*/;
    break;
  case 0xb:
    pcVar1 = (char *)0x105c2f08/*ROM*/;
    break;
  case 0xc:
    pcVar1 = (char *)0x105c2f0c/*ROM*/;
    break;
  case 0xd:
    pcVar1 = (char *)0x105c2f10/*ROM*/;
    break;
  case 0xe:
    pcVar1 = (char *)0x105c2f14/*ROM*/;
    break;
  case 0xf:
    pcVar1 = (char *)0x105c2f18/*ROM*/;
    break;
  case 0x10:
    pcVar1 = (char *)0x105c2f1c/*ROM*/;
    break;
  case 0x11:
    pcVar1 = (char *)0x105c2f20/*ROM*/;
    break;
  case 0x12:
    pcVar1 = (char *)0x105c2f24/*ROM*/;
    break;
  case 0x13:
    pcVar1 = (char *)0x105c2f2c/*ROM*/;
    break;
  case 0x14:
    pcVar1 = (char *)0x105c2f34/*ROM*/;
    break;
  case 0x15:
    pcVar1 = (char *)0x105c2f3c/*ROM*/;
    break;
  case 0x16:
    pcVar1 = (char *)0x105c2f44/*ROM*/;
    break;
  case 0x17:
    pcVar1 = (char *)0x105c2f4c/*ROM*/;
    break;
  case 0x18:
    pcVar1 = (char *)0x105c2f54/*ROM*/;
    break;
  case 0x19:
    pcVar1 = (char *)0x105c2f5c/*ROM*/;
    break;
  default:
    goto LAB_104f05ae;
  }
  format_string_to_buffer_10545140((uint8_t *)0x80010cac/*SDRAM*/,pcVar1,param_3,param_4);
LAB_104f05ae:
  return 0x80010cac/*SDRAM*/;
}

/* @k10d map_mode_index_to_group @ 0x104f05b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t map_mode_index_to_group(uint32_t param_1,uint32_t param_2)

{
  switch(param_2) {
  case 2:
  case 3:
  case 4:
    param_2 = 5;
    break;
  case 6:
  case 7:
  case 8:
    param_2 = 9;
    break;
  case 10:
  case 0xb:
  case 0xc:
    param_2 = 0xd;
    break;
  case 0xe:
  case 0xf:
  case 0x10:
    param_2 = 0x11;
    break;
  case 0x12:
  case 0x13:
  case 0x14:
    param_2 = 0x15;
    break;
  case 0x16:
  case 0x17:
  case 0x18:
    param_2 = 0x19;
  default:
    break;
  }
  return param_2;
}

/* @k10d normalize_mode_index @ 0x104f05e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t normalize_mode_index(uint32_t param_1,uint32_t param_2)

{
  switch(param_2) {
  case 6:
  case 7:
  case 8:
    param_2 = 5;
    break;
  case 10:
  case 0xb:
  case 0xc:
    param_2 = 9;
    break;
  case 0xe:
  case 0xf:
  case 0x10:
    param_2 = 0xd;
    break;
  case 0x12:
  case 0x13:
  case 0x14:
    param_2 = 0x11;
    break;
  case 0x16:
  case 0x17:
  case 0x18:
    param_2 = 0x15;
  default:
    break;
  }
  return param_2;
}

/* @k10d map_even_index_to_odd_104f0610 @ 0x104f0610
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t map_even_index_to_odd_104f0610(uint32_t param_1,uint32_t param_2)

{
  switch(param_2) {
  case 2:
  case 4:
    param_2 = 3;
    break;
  case 6:
  case 8:
    param_2 = 7;
    break;
  case 10:
  case 0xc:
    param_2 = 0xb;
    break;
  case 0xe:
  case 0x10:
    param_2 = 0xf;
    break;
  case 0x12:
  case 0x14:
    param_2 = 0x13;
    break;
  case 0x16:
  case 0x18:
    param_2 = 0x17;
  default:
    break;
  }
  return param_2;
}

/* @k10d map_even_index_to_odd_104f063e @ 0x104f063e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t map_even_index_to_odd_104f063e(uint32_t param_1,uint32_t param_2)

{
  switch(param_2) {
  case 6:
    param_2 = 5;
    break;
  case 8:
    param_2 = 7;
    break;
  case 10:
    param_2 = 9;
    break;
  case 0xc:
    param_2 = 0xb;
    break;
  case 0xe:
    param_2 = 0xd;
    break;
  case 0x10:
    param_2 = 0xf;
    break;
  case 0x12:
    param_2 = 0x11;
    break;
  case 0x14:
    param_2 = 0x13;
    break;
  case 0x16:
    param_2 = 0x15;
    break;
  case 0x18:
    param_2 = 0x17;
  default:
    break;
  }
  return param_2;
}

/* @k10d map_index_to_next_value @ 0x104f067c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t map_index_to_next_value(uint32_t param_1,uint32_t param_2)

{
  switch(param_2) {
  case 3:
    param_2 = 4;
    break;
  case 7:
    param_2 = 8;
    break;
  case 0xb:
    param_2 = 0xc;
    break;
  case 0xf:
    param_2 = 0x10;
    break;
  case 0x13:
    param_2 = 0x14;
    break;
  case 0x17:
    param_2 = 0x18;
  default:
    break;
  }
  return param_2;
}

/* @k10d adjust_index_value @ 0x104f06aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Increments specific integer values by one based on a lookup table.
 * summary:
 *   The function takes an integer parameter and checks it against a set of specific values
 *   (7, 11, 15, 19, 23). If a match is found, it returns the value incremented by one.
 *   Otherwise, it returns the input value unchanged. No memory access or side effects are
 *   observed.
 * @end */

__attribute__((noinline, noipa)) int adjust_index_value(uint32_t param_1,int param_2)

{
  if (param_2 == 7) {
    param_2 = 8;
  }
  else if (param_2 == 0xb) {
    param_2 = 0xc;
  }
  else if (param_2 == 0xf) {
    param_2 = 0x10;
  }
  else if (param_2 == 0x13) {
    param_2 = 0x14;
  }
  else if (param_2 == 0x17) {
    param_2 = 0x18;
  }
  return param_2;
}

/* @k10d get_setting_0xb3 @ 0x104f06da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_0xb3(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xb3);
  return uVar1;
}

/* @k10d classify_state_by_two_checks @ 0x104f06ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns 0, 1, or 2 based on the results of two sequential predicate calls on param_1.
 * summary:
 *   First calls get_setting_0xb3(param_1); if it returns 0 the function returns 0.
 *   Otherwise it calls get_setting_0xb2(param_1) twice: if the first call returns 0 it
 *   returns 1, and if the second call returns 1 it returns 2. The callees are unnamed, so
 *   the specific subsystem is not determinable from this code alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t classify_state_by_two_checks(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = get_setting_0xb3(param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = get_setting_0xb2(param_1);
    if (iVar1 == 0) {
      uVar2 = 1;
    }
    else {
      iVar1 = get_setting_0xb2(param_1);
      if (iVar1 == 1) {
        uVar2 = 2;
      }
    }
  }
  return uVar2;
}

/* @k10d get_setting_0xb4 @ 0x104f072a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_0xb4(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xb4);
  return uVar1;
}

/* @k10d check_buffer_size_by_type @ 0x104f073e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Validates that param_2 meets a minimum size threshold based on the type returned by
 *   get_setting_0xb4.
 * summary:
 *   Calls get_setting_0xb4(param_1) to obtain a type index (0-4). If the type is 0, it
 *   returns 1 (valid). For types 1-4, it checks if param_2 is at least 0xd, 0x11, 0x15, or
 *   0x19 respectively, returning 1 if the size is sufficient and 0 otherwise. Returns 0 if
 *   the type is outside the 0-4 range or if the size check fails.
 * @end */

uint32_t check_buffer_size_by_type(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = get_setting_0xb4(param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = get_setting_0xb4(param_1);
    if (iVar1 == 1) {
      if (param_2 < 0xd) {
        return 0;
      }
    }
    else {
      iVar1 = get_setting_0xb4(param_1);
      if (iVar1 == 2) {
        if (param_2 < 0x11) {
          return 0;
        }
      }
      else {
        iVar1 = get_setting_0xb4(param_1);
        if (iVar1 == 3) {
          if (param_2 < 0x15) {
            return 0;
          }
        }
        else {
          iVar1 = get_setting_0xb4(param_1);
          if (iVar1 != 4) {
            return 0;
          }
          if (param_2 < 0x19) {
            return 0;
          }
        }
      }
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d set_setting_based_on_check @ 0x104f0798
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Sets a specific setting value based on the result of a check function, then calls
 *   another function with the object and value.
 * summary:
 *   The function calls check_object_property_43 twice to check a condition. If the first
 *   check returns 0, it calls setting_set with ID 0xd. If the first check is non-zero and
 *   the second check is also non-zero, it calls setting_set with ID 0x135. Finally, it
 *   calls send_message_with_timeout_104b8a3c with a pointer from the object (offset 0x20)
 *   and the input value param_2. The object structure is accessed via param_1.
 * @end */

void set_setting_based_on_check(int param_1,uint32_t param_2)

{
  uint uVar1;
  
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xd,param_2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x135,param_2);
    }
  }
  cpucom_cam_ctrl_disp1f_05((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2);
  return;
}

/* @k10d get_setting_by_mode_flag_104f07f4 @ 0x104f07f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns a setting value selected by a mode flag from check_object_property_43.
 * summary:
 *   Calls check_object_property_43(param_1) to obtain a flag. If the flag is zero, it reads
 *   setting ID 0xd from the object at *(param_1+0xc) via setting_get. If the flag is non-
 *   zero, it re-checks the flag and, if still non-zero, reads setting ID 0x135 instead.
 *   Returns 0 if the second check fails. The specific meaning of the flag and the two
 *   setting IDs is not determinable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_by_mode_flag_104f07f4(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xd);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x135);
    }
  }
  return uVar2;
}

/* @k10d check_value_in_range_9_to_11 @ 0x104f0842
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns 1 if the result of get_setting_by_mode_flag_104f07f4 is 9, 10, or 11, otherwise
 *   0.
 * summary:
 *   Calls get_setting_by_mode_flag_104f07f4 with param_1 and tests if the returned integer
 *   is in the inclusive range [9, 0xb]. Returns a boolean-like value (1 or 0). The specific
 *   meaning of the values 9-11 is not determinable from this function alone.
 * @end */

uint32_t check_value_in_range_9_to_11(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = get_setting_by_mode_flag_104f07f4(param_1);
  if (((iVar1 == 9) || (iVar1 == 10)) || (iVar1 == 0xb)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d set_setting_based_on_flag_104f0860 @ 0x104f0860
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

void set_setting_based_on_flag_104f0860(int param_1,uint32_t param_2)

{
  uint uVar1;
  
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xe,param_2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x136,param_2);
    }
  }
  return;
}

/* @k10d get_setting_by_mode_flag_104f08ac @ 0x104f08ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns a setting value selected based on the result of check_object_property_43 and a
 *   sub-object pointer.
 * summary:
 *   Calls check_object_property_43 with param_1. If the result is 0, it retrieves setting
 *   0xe from the object at *(param_1 + 0xc). If the result is non-zero, it calls
 *   check_object_property_43 again; if still non-zero, it retrieves setting 0x136 from the
 *   same sub-object. Returns 0 if neither condition is met. The specific meaning of
 *   settings 0xe and 0x136 is not determinable from the provided context.
 * @end */

uint32_t get_setting_by_mode_flag_104f08ac(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xe);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x136);
    }
  }
  return uVar2;
}

/* @k10d set_setting_by_index_check @ 0x104f08fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Checks a condition via check_object_property_43 and writes param_2 to a setting index
 *   derived from param_1+0xc.
 * summary:
 *   Calls check_object_property_43(param_1) to test a condition. If the result is zero, it
 *   calls setting_set with index *(param_1+0xc) and value 0x10. If non-zero, it re-checks
 *   the condition and, if still non-zero, calls setting_set with the same index and value
 *   0x138. The function acts as a conditional setter for a specific configuration
 *   parameter.
 * @end */

void set_setting_by_index_check(int param_1,uint32_t param_2)

{
  uint uVar1;
  
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x10,param_2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x138,param_2);
    }
  }
  return;
}

/* @k10d get_setting_by_mode_flag_104f0946 @ 0x104f0946
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns a setting value selected by the result of a mode/status query on the object.
 * summary:
 *   Calls check_object_property_43(param_1) to obtain a status or mode indicator. If the
 *   result is zero, it reads setting ID 0x10 from the object's sub-block pointer at offset
 *   0xc via setting_get. If the result is non-zero, it re-checks check_object_property_43
 *   and, if still non-zero, reads setting ID 0x138 instead. Returns 0 if the second check
 *   fails or the first check was zero but the logic path doesn't set a value (though the
 *   code structure implies one of the two setting_get calls executes when the first check
 *   is non-zero). The function acts as a conditional selector between two different setting
 *   IDs based on the object's state.
 * @end */

uint32_t get_setting_by_mode_flag_104f0946(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x10);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x138);
    }
  }
  return uVar2;
}

/* @k10d set_mode_dependent_settings @ 0x104f0994
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects and writes two setting values based on a mode index and a status flag.
 * summary:
 *   Switches on param_4 (0-14) to select a pair of setting IDs (uVar3, uVar4). For most
 *   cases, it calls check_object_property_43 to determine which pair to use; case 0 also
 *   calls check_setting_0xbb_is_one to potentially override the values passed to the final
 *   helper. It writes the selected IDs to the settings block via setting_set and calls
 *   process_event_with_7x7_check with the original param_2/param_3.
 * @end */

/* WARNING: Instruction at (ram,0x104f09ac) overlaps instruction at (ram,0x104f09aa)
    */

void set_mode_dependent_settings(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  
  uVar3 = 0;
  switch(param_4) {
  case 0:
    iVar1 = check_setting_0xbb_is_one(param_1);
    if (iVar1 == 0) {
      param_2 = 7;
      param_3 = 7;
    }
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x11;
      uVar4 = 0x12;
    }
    else {
      uVar3 = 0x139;
      uVar4 = 0x13a;
    }
    break;
  case 1:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x13;
      uVar4 = 0x14;
    }
    else {
      uVar3 = 0x13b;
      uVar4 = 0x13c;
    }
    break;
  case 2:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x15;
      uVar4 = 0x16;
    }
    else {
      uVar3 = 0x13d;
      uVar4 = 0x13e;
    }
    break;
  case 3:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x17;
      uVar4 = 0x18;
    }
    else {
      uVar3 = 0x13f;
      uVar4 = 0x140;
    }
    break;
  case 4:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x19;
      uVar4 = 0x1a;
    }
    else {
      uVar3 = 0x141;
      uVar4 = 0x142;
    }
    break;
  case 5:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x1b;
      uVar4 = 0x1c;
    }
    else {
      uVar3 = 0x143;
      uVar4 = 0x144;
    }
    break;
  case 6:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x1d;
      uVar4 = 0x1e;
    }
    else {
      uVar3 = 0x145;
      uVar4 = 0x146;
    }
    break;
  case 7:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x1f;
      uVar4 = 0x20;
    }
    else {
      uVar3 = 0x147;
      uVar4 = 0x148;
    }
    break;
  case 8:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x21;
      uVar4 = 0x22;
    }
    else {
      uVar3 = 0x149;
      uVar4 = 0x14a;
    }
    break;
  case 9:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x23;
      uVar4 = 0x24;
    }
    else {
      uVar3 = 0x14b;
      uVar4 = 0x14c;
    }
    break;
  case 10:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x25;
      uVar4 = 0x26;
    }
    else {
      uVar3 = 0x14d;
      uVar4 = 0x14e;
    }
    break;
  case 0xb:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x27;
      uVar4 = 0x28;
    }
    else {
      uVar3 = 0x14f;
      uVar4 = 0x150;
    }
    break;
  case 0xc:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x29;
      uVar4 = 0x2a;
    }
    else {
      uVar3 = 0x151;
      uVar4 = 0x152;
    }
    break;
  case 0xd:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x2c;
      uVar4 = 0x2d;
    }
    else {
      uVar3 = 0x154;
      uVar4 = 0x155;
    }
    break;
  case 0xe:
    uVar2 = check_object_property_43(param_1);
    if (uVar2 == 0) {
      uVar3 = 0x2f;
      uVar4 = 0x30;
    }
    else {
      uVar3 = 0x157;
      uVar4 = 0x158;
    }
    break;
  default:
    uVar4 = 0;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),uVar3,param_2);
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),uVar4,param_3);
  cpucom_cam_ctrl_disp1f_29((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2,param_3);
  return;
}

/* @k10d read_setting_by_index @ 0x104f0c30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a setting ID from a param_2 index based on a flag from
 *   check_object_property_43, then reads that setting.
 * summary:
 *   Calls check_object_property_43(param_1) to obtain a flag. If the flag is zero, it maps
 *   param_2 (0-0xe) to a low setting ID range (0x11-0x2f); otherwise it maps param_2 to a
 *   high setting ID range (0x139-0x157). It then calls setting_get with the ID from
 *   *(param_1+0xc) and the computed setting ID. The function returns void, discarding the
 *   setting value.
 * @end */

uint32_t read_setting_by_index(int param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    switch(param_2) {
    case 0:
      iVar2 = 0x11;
      break;
    case 1:
      iVar2 = 0x13;
      break;
    case 2:
      iVar2 = 0x15;
      break;
    case 3:
      iVar2 = 0x17;
      break;
    case 4:
      iVar2 = 0x19;
      break;
    case 5:
      iVar2 = 0x1b;
      break;
    case 6:
      iVar2 = 0x1d;
      break;
    case 7:
      iVar2 = 0x1f;
      break;
    case 8:
      iVar2 = 0x21;
      break;
    case 9:
      iVar2 = 0x23;
      break;
    case 10:
      iVar2 = 0x25;
      break;
    case 0xb:
      iVar2 = 0x27;
      break;
    case 0xc:
      iVar2 = 0x29;
      break;
    case 0xd:
      iVar2 = 0x2c;
      break;
    case 0xe:
      iVar2 = 0x2f;
    default:
      break;
    }
  }
  else {
    switch(param_2) {
    case 0:
      iVar2 = 0x139;
      break;
    case 1:
      iVar2 = 0x13b;
      break;
    case 2:
      iVar2 = 0x13d;
      break;
    case 3:
      iVar2 = 0x13f;
      break;
    case 4:
      iVar2 = 0x141;
      break;
    case 5:
      iVar2 = 0x143;
      break;
    case 6:
      iVar2 = 0x145;
      break;
    case 7:
      iVar2 = 0x147;
      break;
    case 8:
      iVar2 = 0x149;
      break;
    case 9:
      iVar2 = 0x14b;
      break;
    case 10:
      iVar2 = 0x14d;
      break;
    case 0xb:
      iVar2 = 0x14f;
      break;
    case 0xc:
      iVar2 = 0x151;
      break;
    case 0xd:
      iVar2 = 0x154;
      break;
    case 0xe:
      iVar2 = 0x157;
    default:
      break;
    }
  }
  /* stock returns this call's result (it is the last call; r4 untouched after it) */
  return setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar2);
}

/* @k10d get_setting_by_index_and_mode @ 0x104f0d28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_by_index_and_mode(int param_1,uint param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    switch(param_2) {
    case 0:
      iVar3 = 0x12;
      break;
    case 1:
      iVar3 = 0x14;
      break;
    case 2:
      iVar3 = 0x16;
      break;
    case 3:
      iVar3 = 0x18;
      break;
    case 4:
      iVar3 = 0x1a;
      break;
    case 5:
      iVar3 = 0x1c;
      break;
    case 6:
      iVar3 = 0x1e;
      break;
    case 7:
      iVar3 = 0x20;
      break;
    case 8:
      iVar3 = 0x22;
      break;
    case 9:
      iVar3 = 0x24;
      break;
    case 10:
      iVar3 = 0x26;
      break;
    case 0xb:
      iVar3 = 0x28;
      break;
    case 0xc:
      iVar3 = 0x2a;
      break;
    case 0xd:
      iVar3 = 0x2d;
      break;
    case 0xe:
      iVar3 = 0x30;
    default:
      break;
    }
  }
  else {
    switch(param_2) {
    case 0:
      iVar3 = 0x13a;
      break;
    case 1:
      iVar3 = 0x13c;
      break;
    case 2:
      iVar3 = 0x13e;
      break;
    case 3:
      iVar3 = 0x140;
      break;
    case 4:
      iVar3 = 0x142;
      break;
    case 5:
      iVar3 = 0x144;
      break;
    case 6:
      iVar3 = 0x146;
      break;
    case 7:
      iVar3 = 0x148;
      break;
    case 8:
      iVar3 = 0x14a;
      break;
    case 9:
      iVar3 = 0x14c;
      break;
    case 10:
      iVar3 = 0x14e;
      break;
    case 0xb:
      iVar3 = 0x150;
      break;
    case 0xc:
      iVar3 = 0x152;
      break;
    case 0xd:
      iVar3 = 0x155;
      break;
    case 0xe:
      iVar3 = 0x158;
    default:
      break;
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d get_setting_by_mode_index_104f0e20 @ 0x104f0e20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_by_mode_index_104f0e20(int param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    if (param_2 == 0xc) {
      iVar3 = 0x2b;
    }
    else if (param_2 == 0xd) {
      iVar3 = 0x2e;
    }
    else if (param_2 == 0xe) {
      iVar3 = 0x31;
    }
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      if (param_2 == 0xc) {
        iVar3 = 0x153;
      }
      else if (param_2 == 0xd) {
        iVar3 = 0x156;
      }
      else if (param_2 == 0xe) {
        iVar3 = 0x159;
      }
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d set_setting_by_mode_and_index @ 0x104f0e98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

void set_setting_by_mode_and_index(int param_1,uint32_t param_2,int param_3)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    if (param_3 == 0xc) {
      uVar2 = 0x2b;
    }
    else if (param_3 == 0xd) {
      uVar2 = 0x2e;
    }
    else if (param_3 == 0xe) {
      uVar2 = 0x31;
    }
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      if (param_3 == 0xc) {
        uVar2 = 0x153;
      }
      else if (param_3 == 0xd) {
        uVar2 = 0x156;
      }
      else if (param_3 == 0xe) {
        uVar2 = 0x159;
      }
    }
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),uVar2,param_2);
  return;
}

/* @k10d get_setting_0xc3 @ 0x104f0f14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xc3(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc3);
  return uVar1;
}

/* @k10d select_and_copy_rodata_entry @ 0x104f0f28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a 4-byte rodata entry by index and passes it to a helper function.
 * summary:
 *   The function uses a large switch statement on param_2 to select a pointer to one of 88
 *   consecutive 4-byte data entries in the 0x105c2f64-0x105c3224 range. It then calls
 *   format_string_to_buffer_10545140 with the fixed SDRAM address 0x80010cb1, the selected
 *   rodata pointer, and two additional arguments (in_r6, in_r7). The function returns the
 *   constant 0x80010cb1. The specific role of the data entries and the helper function is
 *   not determinable from the provided context.
 * @end */

uint32_t select_and_copy_rodata_entry(uint32_t param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  char *pcVar1;
  
  switch(param_2) {
  case 0:
    pcVar1 = &DAT_105c2f64/*ROM*/;
    break;
  case 1:
    pcVar1 = &DAT_105c2f6c/*ROM*/;
    break;
  case 2:
    pcVar1 = &DAT_105c2f74/*ROM*/;
    break;
  case 3:
    pcVar1 = &DAT_105c2f7c/*ROM*/;
    break;
  case 4:
    pcVar1 = &DAT_105c2f84/*ROM*/;
    break;
  case 5:
    pcVar1 = &DAT_105c2f8c/*ROM*/;
    break;
  case 6:
    pcVar1 = &DAT_105c2f94/*ROM*/;
    break;
  case 7:
    pcVar1 = &DAT_105c2f9c/*ROM*/;
    break;
  case 8:
    pcVar1 = &DAT_105c2fa4/*ROM*/;
    break;
  case 9:
    pcVar1 = &DAT_105c2fac/*ROM*/;
    break;
  case 10:
    pcVar1 = &DAT_105c2fb4/*ROM*/;
    break;
  case 0xb:
    pcVar1 = &DAT_105c2fbc/*ROM*/;
    break;
  case 0xc:
    pcVar1 = &DAT_105c2fc4/*ROM*/;
    break;
  case 0xd:
    pcVar1 = &DAT_105c2fcc/*ROM*/;
    break;
  case 0xe:
    pcVar1 = &DAT_105c2fd4/*ROM*/;
    break;
  case 0xf:
    pcVar1 = &DAT_105c2fdc/*ROM*/;
    break;
  case 0x10:
    pcVar1 = &DAT_105c2fe4/*ROM*/;
    break;
  case 0x11:
    pcVar1 = &DAT_105c2fec/*ROM*/;
    break;
  case 0x12:
    pcVar1 = &DAT_105c2ff4/*ROM*/;
    break;
  case 0x13:
    pcVar1 = &DAT_105c2ffc/*ROM*/;
    break;
  case 0x14:
    pcVar1 = &DAT_105c3004/*ROM*/;
    break;
  case 0x15:
    pcVar1 = &DAT_105c300c/*ROM*/;
    break;
  case 0x16:
    pcVar1 = &DAT_105c3014/*ROM*/;
    break;
  case 0x17:
    pcVar1 = &DAT_105c301c/*ROM*/;
    break;
  case 0x18:
    pcVar1 = &DAT_105c3024/*ROM*/;
    break;
  case 0x19:
    pcVar1 = &DAT_105c302c/*ROM*/;
    break;
  case 0x1a:
    pcVar1 = &DAT_105c3034/*ROM*/;
    break;
  case 0x1b:
    pcVar1 = &DAT_105c303c/*ROM*/;
    break;
  case 0x1c:
    pcVar1 = &DAT_105c3044/*ROM*/;
    break;
  case 0x1d:
    pcVar1 = &DAT_105c304c/*ROM*/;
    break;
  case 0x1e:
    pcVar1 = &DAT_105c3054/*ROM*/;
    break;
  case 0x1f:
    pcVar1 = &DAT_105c305c/*ROM*/;
    break;
  case 0x20:
    pcVar1 = &DAT_105c3064/*ROM*/;
    break;
  case 0x21:
    pcVar1 = &DAT_105c306c/*ROM*/;
    break;
  case 0x22:
    pcVar1 = &DAT_105c3074/*ROM*/;
    break;
  case 0x23:
    pcVar1 = &DAT_105c307c/*ROM*/;
    break;
  case 0x24:
    pcVar1 = &DAT_105c3084/*ROM*/;
    break;
  case 0x25:
    pcVar1 = &DAT_105c308c/*ROM*/;
    break;
  case 0x26:
    pcVar1 = &DAT_105c3094/*ROM*/;
    break;
  case 0x27:
    pcVar1 = &DAT_105c309c/*ROM*/;
    break;
  case 0x28:
    pcVar1 = &DAT_105c30a4/*ROM*/;
    break;
  case 0x29:
    pcVar1 = &DAT_105c30ac/*ROM*/;
    break;
  case 0x2a:
    pcVar1 = &DAT_105c30b4/*ROM*/;
    break;
  case 0x2b:
    pcVar1 = &DAT_105c30bc/*ROM*/;
    break;
  case 0x2c:
    pcVar1 = &DAT_105c30c4/*ROM*/;
    break;
  case 0x2d:
    pcVar1 = &DAT_105c30cc/*ROM*/;
    break;
  case 0x2e:
    pcVar1 = &DAT_105c30d4/*ROM*/;
    break;
  case 0x2f:
    pcVar1 = &DAT_105c30dc/*ROM*/;
    break;
  case 0x30:
    pcVar1 = &DAT_105c30e4/*ROM*/;
    break;
  case 0x31:
    pcVar1 = &DAT_105c30ec/*ROM*/;
    break;
  case 0x32:
    pcVar1 = &DAT_105c30f4/*ROM*/;
    break;
  case 0x33:
    pcVar1 = &DAT_105c30fc/*ROM*/;
    break;
  case 0x34:
    pcVar1 = &DAT_105c3104/*ROM*/;
    break;
  case 0x35:
    pcVar1 = &DAT_105c310c/*ROM*/;
    break;
  case 0x36:
    pcVar1 = &DAT_105c3114/*ROM*/;
    break;
  case 0x37:
    pcVar1 = &DAT_105c311c/*ROM*/;
    break;
  case 0x38:
    pcVar1 = &DAT_105c3124/*ROM*/;
    break;
  case 0x39:
    pcVar1 = &DAT_105c312c/*ROM*/;
    break;
  case 0x3a:
    pcVar1 = &DAT_105c3134/*ROM*/;
    break;
  case 0x3b:
    pcVar1 = &DAT_105c313c/*ROM*/;
    break;
  case 0x3c:
    pcVar1 = &DAT_105c3144/*ROM*/;
    break;
  case 0x3d:
    pcVar1 = &DAT_105c314c/*ROM*/;
    break;
  case 0x3e:
    pcVar1 = &DAT_105c3154/*ROM*/;
    break;
  case 0x3f:
    pcVar1 = &DAT_105c315c/*ROM*/;
    break;
  case 0x40:
    pcVar1 = &DAT_105c3164/*ROM*/;
    break;
  case 0x41:
    pcVar1 = &DAT_105c316c/*ROM*/;
    break;
  case 0x42:
    pcVar1 = &DAT_105c3174/*ROM*/;
    break;
  case 0x43:
    pcVar1 = &DAT_105c317c/*ROM*/;
    break;
  case 0x44:
    pcVar1 = &DAT_105c3184/*ROM*/;
    break;
  case 0x45:
    pcVar1 = &DAT_105c318c/*ROM*/;
    break;
  case 0x46:
    pcVar1 = &DAT_105c3194/*ROM*/;
    break;
  case 0x47:
    pcVar1 = &DAT_105c319c/*ROM*/;
    break;
  case 0x48:
    pcVar1 = &DAT_105c31a4/*ROM*/;
    break;
  case 0x49:
    pcVar1 = &DAT_105c31ac/*ROM*/;
    break;
  case 0x4a:
    pcVar1 = &DAT_105c31b4/*ROM*/;
    break;
  case 0x4b:
    pcVar1 = &DAT_105c31bc/*ROM*/;
    break;
  case 0x4c:
    pcVar1 = &DAT_105c31c4/*ROM*/;
    break;
  case 0x4d:
    pcVar1 = &DAT_105c31cc/*ROM*/;
    break;
  case 0x4e:
    pcVar1 = &DAT_105c31d4/*ROM*/;
    break;
  case 0x4f:
    pcVar1 = &DAT_105c31dc/*ROM*/;
    break;
  case 0x50:
    pcVar1 = &DAT_105c31e4/*ROM*/;
    break;
  case 0x51:
    pcVar1 = &DAT_105c31ec/*ROM*/;
    break;
  case 0x52:
    pcVar1 = &DAT_105c31f4/*ROM*/;
    break;
  case 0x53:
    pcVar1 = &DAT_105c31fc/*ROM*/;
    break;
  case 0x54:
    pcVar1 = &DAT_105c3204/*ROM*/;
    break;
  case 0x55:
    pcVar1 = &DAT_105c320c/*ROM*/;
    break;
  case 0x56:
    pcVar1 = &DAT_105c3214/*ROM*/;
    break;
  case 0x57:
    pcVar1 = &DAT_105c321c/*ROM*/;
    break;
  case 0x58:
    pcVar1 = &DAT_105c3224/*ROM*/;
    break;
  default:
    return 0x80010cb1/*SDRAM*/;
  }
  format_string_to_buffer_10545140((uint8_t *)0x80010cb1/*SDRAM*/,pcVar1,r6_in,r7_in);
  return 0x80010cb1/*SDRAM*/;
}

