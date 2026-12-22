/*
 * ShootingCtrlOpsB (84 shooting control helpers from 256_, VA 0x104f1372..0x104f2854)
 * Consolidated from 256_debug_menu_settings (84 functions).
 * VA range: 0x104f1372..0x104f2854.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_ctrl_ops_b.h"
#include "ae_settings_mgr_277.h"
#include "cpucom_cam_ctrl.h"
#include "camera_settings_store.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"
#include "ev_display_mapping.h"
#include "console_uart.h"
#include "cpucom_button_status.h"
#include "battery_monitor.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_strobe_info.h"
#include "cpucom_ae_info.h"
#include "cpucom_lens_info.h"
#include "settings_pair_mgr.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_ctx.h"

/* @k10d set_bit_in_object_field @ 0x104f1372
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit field at offset 0x18 of an object, sets or clears its LSB based on
 *   param_2, and writes it back.
 * summary:
 *   Calls get_or_init_singleton_object_1051d40e to obtain a pointer, then
 *   read_bounded_array_element_1051d696 to read a uint at offset 0x18. If param_2 is 0,
 *   clears bit 0 of the value; otherwise sets bit 0. The modified value is written back via
 *   update_camera_state_flags. The specific object and field semantics are unknown because
 *   the callees are unnamed.
 * @end */

void set_bit_in_object_field(uint32_t param_1,int param_2)

{
  void *pvVar1;
  uint uVar2;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,0x18);
  if (param_2 == 0) {
    uVar2 = uVar2 & 0xfffffffe;
  }
  else {
    uVar2 = uVar2 | 1;
  }
  update_camera_state_flags(pvVar1,0x18,uVar2);
  return;
}

/* @k10d test_bit_in_object_field @ 0x104f13ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns whether bit 0 of a 24-bit field in an object is set.
 * summary:
 *   Calls get_or_init_singleton_object_1051d40e to obtain an object pointer, then calls
 *   read_bounded_array_element_1051d696 with that pointer and offset 0x18 to read a value.
 *   It tests the least significant bit of the returned value and returns a boolean result.
 *   The specific meaning of the object and field is not determinable from the provided
 *   information.
 * @end */

bool test_bit_in_object_field(uint32_t param_x0)

{
  void *pvVar1;
  uint uVar2;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,0x18);
  return (uVar2 & 1) != 0;
}

/* @k10d set_flag_bit1_in_word_at_offset_0x18 @ 0x104f13d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit word at offset 0x18 from an object, clears or sets its bit 1 based on
 *   param_2, and writes it back.
 * summary:
 *   The function obtains a pointer via get_or_init_singleton_object_1051d40e, reads a
 *   32-bit value at offset 0x18 using read_bounded_array_element_1051d696, and modifies bit
 *   1 (value 2) of that word. If param_2 is 0, bit 1 is cleared; otherwise, it is set. The
 *   modified value is written back via update_camera_state_flags. The specific object and
 *   the meaning of the flag are not determinable from the provided pseudocode and unnamed
 *   callees.
 * @end */

void set_flag_bit1_in_word_at_offset_0x18(uint32_t param_1,int param_2)

{
  void *pvVar1;
  uint uVar2;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,0x18);
  if (param_2 == 0) {
    uVar2 = uVar2 & 0xfffffffd;
  }
  else {
    uVar2 = uVar2 | 2;
  }
  update_camera_state_flags(pvVar1,0x18,uVar2);
  return;
}

/* @k10d check_status_bit1 @ 0x104f140c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_status_bit1(uint32_t param_x0)

{
  void *pvVar1;
  uint uVar2;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,0x18);
  return (uVar2 & 2) != 0;
}

/* @k10d set_setting_based_on_flag_104f142e @ 0x104f142e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Sets a setting value to 0 or 0x128 based on a flag check, then forwards the value to
 *   another handler.
 * summary:
 *   The function calls check_object_property_43 twice to check a condition. If the
 *   condition is false, it calls setting_set with value 0; if true, it calls setting_set
 *   with value 0x128. In both cases, it uses the integer at offset 0xc of param_1 as the
 *   setting ID. Finally, it calls dispatch_parameterized_request with the pointer at offset
 *   0x20 of param_1 and the original param_2 value.
 * @end */

void set_setting_based_on_flag_104f142e(int param_1,uint32_t param_2)

{
  uint uVar1;
  
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0,param_2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x128,param_2);
    }
  }
  cpucom_cam_ctrl_disp2f_param((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2);
  return;
}

/* @k10d get_setting_by_mode_flag_104f147e @ 0x104f147e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns a camera setting value selected by a mode flag, using a sub-block offset of
 *   0x128 when the flag is set.
 * summary:
 *   If param_2 is 0, it reads a field at param_1+0x20, passes it to
 *   compute_three_values_from_object, and masks the result to 8 bits. Otherwise it calls
 *   check_object_property_43 twice; if the second call is non-zero it sets offset 0x128,
 *   else 0, then calls setting_get with the id at param_1+0xc and that offset. The final
 *   value is returned in r4.
 * @end */

uint get_setting_by_mode_flag_104f147e(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0) {
    uVar1 = cpucom_cam_ctrl_query_body_status((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)));
    uVar1 = uVar1 & 0xff;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar2 = 0;
    }
    else {
      uVar1 = check_object_property_43(param_1);
      if (uVar1 == 0) {
        return 0;
      }
      iVar2 = 0x128;
    }
    uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar2);
  }
  return uVar1;
}

/* @k10d update_setting_based_on_check @ 0x104f14cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Conditionally sets a setting value based on the result of a check function, then passes
 *   a related setting to a helper.
 * summary:
 *   Calls check_object_property_43 to check a condition. If the check returns 0, it sets
 *   the setting at offset 0xc to 1; otherwise, if the check returns non-zero again, it sets
 *   it to 0x129. It then reads setting 0xc1 and calls process_event_with_timeout with the
 *   value at offset 0x20, param_2, and the read setting.
 * @end */

void update_setting_based_on_check(int param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),1,param_2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x129,param_2);
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc1);
  cpucom_cam_ctrl_disp1f_03((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2,uVar2);
  return;
}

/* @k10d get_setting_or_compute_value @ 0x104f152c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns a setting value or a computed result based on a mode flag and object state.
 * summary:
 *   If param_2 is zero, it constructs a temporary object, calls a helper with a field from
 *   param_1, invokes virtual slot 2, and passes the result to
 *   ev_map_mode_code_to_index_1045b3e8. Otherwise, it checks the return value of
 *   check_object_property_43; if zero, it reads setting ID 1, otherwise it reads setting ID
 *   0x129 (if check_object_property_43 is non-zero again). The function returns the
 *   resulting value.
 * @end */

uint32_t get_setting_or_compute_value(int param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  cls_105a6d8c acStack_24 [7];
  
  uVar2 = 0;
  if (param_2 == 0) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
    cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
    uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 7);
    uVar2 = ev_map_mode_code_to_index_1045b3e8(*(uint32_t *)(param_1 + 0x44),uVar1 & 0xff,2);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),1);
    }
    else {
      uVar1 = check_object_property_43(param_1);
      if (uVar1 != 0) {
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x129);
      }
    }
  }
  return uVar2;
}

/* @k10d query_object_property_via_temp_104f15c4 @ 0x104f15c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, queries a property, and
 *   returns the result.
 * summary:
 *   The function allocates a temporary instance of cls_105a6d8c on the stack. It calls
 *   cpucom_status_get_pkt_b with a value from param_1+8 and the temporary object. It then
 *   invokes virtual slot 2 (cpucom_body_status_get_field) on the temporary object
 *   with an argument of 0x28, masking the result to a byte. Finally, it calls
 *   ev_map_mode_code_to_index_1045b3e8 with a value from param_1+0x44, the masked byte, and
 *   the constant 2, returning the result of this call. The temporary object is destroyed
 *   before returning.
 * @end */

uint32_t query_object_property_via_temp_104f15c4(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x28);
  uVar2 = ev_map_mode_code_to_index_1045b3e8(*(uint32_t *)(param_1 + 0x44),uVar1 & 0xff,2);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar2;
}

/* @k10d update_two_settings_by_mode @ 0x104f1620
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes two setting entries (indices 3/2 or 299/0x12a) based on a mode flag, optionally
 *   transforming values via helpers.
 * summary:
 *   Checks a mode/state via check_object_property_43(param_1). If zero, it writes param_2
 *   (or map_index_to_code_104f1714 result if param_3==0) to setting index 3, and param_2
 *   (or map_index_to_offset_104f1742 result if param_3==1) to setting index 2. If non-zero,
 *   it repeats the logic but writes to indices 299 and 0x12a. Finally, it calls
 *   process_event_with_lock_104b9428 with a pointer from param_1+0x20 and param_2. The
 *   specific camera subsystem is not identifiable from the available callee names.
 * @end */

void update_two_settings_by_mode(int param_1,uint32_t param_2,int param_3)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    uVar2 = param_2;
    if (param_3 == 0) {
      uVar2 = map_index_to_code_104f1714(param_1,param_2);
    }
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),3,uVar2);
    uVar2 = param_2;
    if (param_3 == 1) {
      uVar2 = map_index_to_offset_104f1742(param_1,param_2);
    }
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),2,uVar2);
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      uVar2 = param_2;
      if (param_3 == 0) {
        uVar2 = map_index_to_code_104f1714(param_1,param_2);
      }
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),299,uVar2);
      uVar2 = param_2;
      if (param_3 == 1) {
        uVar2 = map_index_to_offset_104f1742(param_1,param_2);
      }
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x12a,uVar2);
    }
  }
  cpucom_cam_ctrl_disp1f_04((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),param_2);
  return;
}

/* @k10d get_setting_by_mode_flag_104f16cc @ 0x104f16cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a setting ID based on a flag from check_object_property_43 and param_2, then
 *   reads that setting via setting_get.
 * summary:
 *   The function calls check_object_property_43(param_1) to obtain a status/flag value. If
 *   the flag is 0, it selects setting ID 3 (if param_2==1) or 2 (otherwise). If the flag is
 *   non-zero, it re-checks the flag and selects ID 299 (0x12b) or 298 (0x12a) based on
 *   param_2. Finally, it calls setting_get with the object pointer at param_1+0xc and the
 *   selected ID, returning the result. The specific camera subsystem is not identifiable
 *   from the available information.
 * @end */

uint32_t get_setting_by_mode_flag_104f16cc(int param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    if (param_2 == 1) {
      iVar3 = 3;
    }
    else {
      iVar3 = 2;
    }
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      if (param_2 == 1) {
        iVar3 = 299;
      }
      else {
        iVar3 = 0x12a;
      }
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d map_index_to_code_104f1714 @ 0x104f1714
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t map_index_to_code_104f1714(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 4:
    uVar1 = 4;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 8:
    uVar1 = 8;
    break;
  case 10:
    uVar1 = 9;
    break;
  case 0xc:
    uVar1 = 0xc;
  default:
    break;
  }
  return uVar1;
}

/* @k10d map_index_to_offset_104f1742 @ 0x104f1742
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Maps a small integer index to a corresponding offset value via a lookup table.
 * summary:
 *   The function takes two parameters but only uses param_2 as a switch key. It returns a
 *   specific integer value based on the case of param_2, effectively acting as a lookup
 *   table or mapping function. No memory writes or external calls are made. The role is
 *   purely computational mapping.
 * @end */

__attribute__((noinline, noipa)) uint32_t map_index_to_offset_104f1742(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
  case 3:
    uVar1 = 2;
    break;
  case 4:
    uVar1 = 4;
    break;
  case 5:
  case 7:
    uVar1 = 6;
    break;
  case 8:
    uVar1 = 8;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  case 0xc:
    uVar1 = 0xc;
  default:
    break;
  }
  return uVar1;
}

/* @k10d select_and_copy_string_by_index @ 0x104f177c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t select_and_copy_string_by_index(uint32_t param_1,uint32_t param_2,void *param_3,void *param_4)

{
  char *pcVar1;
  
  switch(param_2) {
  case 0:
    pcVar1 = &DAT_105c322c/*ROM*/;
    break;
  case 1:
    pcVar1 = (char *)0x105c3234/*ROM*/;
    break;
  case 2:
    pcVar1 = (char *)0x105c323c/*ROM*/;
    break;
  case 3:
    pcVar1 = (char *)0x105c3244/*ROM*/;
    break;
  case 4:
    pcVar1 = (char *)0x105c324c/*ROM*/;
    break;
  case 5:
    pcVar1 = (char *)0x105c3254/*ROM*/;
    break;
  case 6:
    pcVar1 = (char *)0x105c325c/*ROM*/;
    break;
  case 7:
    pcVar1 = (char *)0x105c3264/*ROM*/;
    break;
  case 8:
    pcVar1 = (char *)0x105c326c/*ROM*/;
    break;
  case 9:
    pcVar1 = (char *)0x105c3270/*ROM*/;
    break;
  case 10:
    pcVar1 = (char *)0x105c3278/*ROM*/;
    break;
  case 0xb:
    pcVar1 = (char *)0x105c3280/*ROM*/;
    break;
  case 0xc:
    pcVar1 = (char *)0x105c3288/*ROM*/;
    break;
  default:
    goto LAB_104f1802;
  }
  format_string_to_buffer_10545140((uint8_t *)0x80010cb8/*SDRAM*/,pcVar1,param_3,param_4);
LAB_104f1802:
  return 0x80010cb8/*SDRAM*/;
}

/* @k10d get_setting_0xb2 @ 0x104f180c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_0xb2(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xb2);
  return uVar1;
}

/* @k10d get_setting_delay_ms_104f1820 @ 0x104f1820
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Maps a 0-3 setting value to a millisecond delay of 0, 3000, 10000, or 30000.
 * summary:
 *   Reads setting id 0x97 from the object at param_1+0xc via setting_get. Returns 0 for
 *   values 0 or >=4, 3000 for 1, 10000 for 2, and 30000 for 3. The specific camera
 *   subsystem for setting 0x97 is not identifiable from the pseudocode alone.
 * @end */

uint32_t get_setting_delay_ms_104f1820(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x97);
  if (iVar1 == 1) {
    uVar2 = 3000;
  }
  else if (iVar1 == 2) {
    uVar2 = 10000;
  }
  else if (iVar1 == 3) {
    uVar2 = 30000;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d get_setting_delay_ms_104f1868 @ 0x104f1868
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Maps a setting value (id 0x73) to a delay in milliseconds (0, 1000, 3000, or 5000).
 * summary:
 *   Reads setting id 0x73 from the object at param_1+0xc via setting_get. Returns 0 for
 *   values 3 or unknown, 1000 for 0, 3000 for 1, and 5000 for 2. The caller
 *   process_mode_event_flags uses this to drive a timed mode/display state transition.
 * @end */

uint32_t get_setting_delay_ms_104f1868(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x73);
  if (iVar1 == 0) {
    uVar2 = 1000;
  }
  else if (iVar1 == 1) {
    uVar2 = 3000;
  }
  else if (iVar1 == 2) {
    uVar2 = 5000;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d check_setting_0x74_is_one @ 0x104f18b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0x74_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x74);
  return iVar1 == 1;
}

/* @k10d check_setting_0x75_is_one @ 0x104f18ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0x75_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x75);
  return iVar1 == 1;
}

/* @k10d check_setting_0x76_is_one @ 0x104f18ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0x76_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x76);
  return iVar1 == 1;
}

/* @k10d check_setting_0x81_is_one @ 0x104f190a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0x81_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x81);
  return iVar1 == 1;
}

/* @k10d set_setting_0x81_flag @ 0x104f1928
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Sets setting ID 0x81 to 1 or 0 based on the boolean value of param_2.
 * summary:
 *   Reads a pointer from offset 0xc of param_1 and passes it to setting_set along with the
 *   constant ID 0x81. The value written is 1 if param_2 is non-zero, otherwise 0. This acts
 *   as a boolean setter for a specific configuration flag.
 * @end */

void set_setting_0x81_flag(int param_1,int param_2)

{
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x81,(uint)(param_2 != 0));
  return;
}

/* @k10d check_setting_0x77_is_one @ 0x104f1946
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0x77_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x77);
  return iVar1 == 1;
}

/* @k10d read_setting_at_offset_0xcc @ 0x104f1964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

void read_setting_at_offset_0xcc(int param_1)

{
  setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xcc);
  return;
}

/* @k10d query_object_property_byte_104f1978 @ 0x104f1978
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a field from param_1, and
 *   returns a byte from a virtual call.
 * summary:
 *   Allocates a stack object via cpucom_body_status_new. Calls cpucom_status_get_pkt_b with the
 *   value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_body_status_get_field) on the object with argument 6, masks the result to
 *   a byte, and deletes the object. The specific camera subsystem is not identifiable from
 *   the provided callees.
 * @end */

uint query_object_property_byte_104f1978(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 6);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}

/* @k10d query_object_byte_property_104f19c4 @ 0x104f19c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns a byte from
 *   a virtual call.
 * summary:
 *   The function calls two unknown initializers, then constructs a temporary instance of
 *   cls_105a6d8c on the stack. It passes the value at offset 8 of param_1 to
 *   cpucom_status_get_pkt_b, likely configuring the temporary object. It then invokes
 *   virtual slot 2 of the temporary object with argument 0x27, destroys the object, and
 *   returns the low byte of the result.
 * @end */

uint query_object_byte_property_104f19c4(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x27);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}

/* @k10d query_object_byte_at_offset @ 0x104f1a20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, and returns a
 *   byte from the result.
 * summary:
 *   Allocates a stack object via cpucom_body_status_new. Calls cpucom_status_get_pkt_b with a
 *   pointer derived from param_1+8 and the new object. Calls virtual slot 2
 *   (cpucom_body_status_get_field) on the object with offset 8. Deletes the object
 *   and returns the low byte of the result.
 * @end */

uint query_object_byte_at_offset(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 8);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}

/* @k10d query_object_via_temp_buffer_104f1a6c @ 0x104f1a6c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6d8c object, passes it to cpucom_status_get_pkt_b with a
 *   field from param_1, then calls virtual slot 2 on the temp object and returns the
 *   result.
 * summary:
 *   Allocates a stack-local cls_105a6d8c instance via cpucom_body_status_new. Calls
 *   cpucom_status_get_pkt_b with the value at param_1+8 and the new object as arguments.
 *   Then invokes virtual method slot 2 (cpucom_body_status_get_field) on the
 *   temporary object with argument 9, capturing the return value. Finally deletes the
 *   temporary object and returns the captured value. The role of cpucom_status_get_pkt_b
 *   and the meaning of the constant 9 are unknown.
 * @end */

int query_object_via_temp_buffer_104f1a6c(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 9);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return iVar1;
}

/* @k10d query_object_byte_property_104f1ab6 @ 0x104f1ab6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns a byte from
 *   a virtual query.
 * summary:
 *   Allocates a stack instance of cls_105a6d8c. Calls cpucom_status_get_pkt_b with the
 *   value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_body_status_get_field) on the object with argument 0. Deletes the object
 *   and returns the low 8 bits of the result.
 * @end */

__attribute__((noinline, noipa)) uint query_object_byte_property_104f1ab6(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}

/* @k10d call_two_helpers_in_sequence_104f1b02 @ 0x104f1b02
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls query_object_byte_property_104f1ab6 with param_1, then passes param_1 and the
 *   first result to map_index_to_byte_count, returning the second result.
 * summary:
 *   A thin wrapper that chains two callees: the first callee takes param_1 and returns a
 *   value, which is forwarded as the second argument to the second callee along with the
 *   original param_1. The final return value is whatever map_index_to_byte_count produces.
 *   No other side effects or globals are touched in this function.
 * @end */

uint32_t call_two_helpers_in_sequence_104f1b02(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = query_object_byte_property_104f1ab6(param_1);
  uVar2 = map_index_to_byte_count(param_1,uVar1);
  return uVar2;
}

/* @k10d query_object_property_25 @ 0x104f1b16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint8_t query_object_property_25(int param_1)

{
  uint8_t uVar1;
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_button_status_get_field((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (int)(0x19));
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return uVar1;
}

/* @k10d check_object_property_43 @ 0x104f1b60
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns whether
 *   virtual slot 2 with arg 0x2b equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6d8c via cpucom_body_status_new. Calls
 *   cpucom_status_get_pkt_b with the value at param_1+8 and the new object. Invokes virtual
 *   method slot 2 (cpucom_body_status_get_field) on the object with argument 0x2b
 *   (43). Deletes the object and returns a boolean indicating if the result was 1.
 * @end */

__attribute__((noinline, noipa)) uint check_object_property_43(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return (uint)(iVar1 == 1);
}

/* @k10d map_index_to_byte_count @ 0x104f1bb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t map_index_to_byte_count(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
  case 1:
  case 2:
    uVar1 = 8;
    break;
  case 3:
    uVar1 = 10;
    break;
  case 4:
    uVar1 = 0xe;
    break;
  case 5:
  case 7:
  case 10:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 0xe;
    break;
  case 8:
    uVar1 = 0x1e;
    break;
  case 9:
    uVar1 = 0x1c;
    break;
  case 0xb:
    uVar1 = 0x1e;
    break;
  case 0xc:
    uVar1 = 0x1c;
    break;
  case 0xd:
  case 0xe:
    uVar1 = 0x16;
    break;
  case 0xf:
    uVar1 = 0xc;
    break;
  case 0x10:
    uVar1 = 0x18;
    break;
  case 0x11:
    uVar1 = 0x18;
  default:
    break;
  }
  return uVar1;
}

/* @k10d return_0x18_stub_104f1c36 @ 0x104f1c36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 256_debug_menu_settings (address-natural: after map_index_to_byte_count 0x104f1bb0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x18_stub_104f1c36(void)

{
  return 0x18;
}

/* @k10d FUN_104f1c3a @ 0x104f1c3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 256_debug_menu_settings (address-natural: after map_index_to_byte_count 0x104f1bb0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104f1c3a(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 1;
    break;
  case 2:
    uVar1 = 2;
    break;
  case 3:
    uVar1 = 3;
    break;
  case 4:
    uVar1 = 4;
    break;
  case 5:
    uVar1 = 5;
    break;
  case 6:
    uVar1 = 6;
    break;
  case 7:
    uVar1 = 7;
    break;
  case 8:
    uVar1 = 8;
    break;
  case 9:
    uVar1 = 9;
  default:
    break;
  }
  return uVar1;
}

/* @k10d call_helper_on_field_0x24 @ 0x104f1c74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x24 of the object in param_1 and passes it to
 *   dispatch_class_state_two_or_three, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0x24 and forwards that value as
 *   the sole argument to dispatch_class_state_two_or_three. The return value of
 *   dispatch_class_state_two_or_three is returned directly to the caller. No other side
 *   effects, globals, or camera-specific operations are visible in the pseudocode, and the
 *   callee's role is unknown, so no subsystem can be inferred.
 * @end */

uint32_t call_helper_on_field_0x24(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = battery_monitor_get_active_level((BatteryMonitor *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  return uVar1;
}

/* @k10d get_setting_0x96 @ 0x104f1c86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0x96(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x96);
  return uVar1;
}

/* @k10d get_setting_0xa3 @ 0x104f1c9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xa3(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xa3);
  return uVar1;
}

/* @k10d get_setting_0xa4 @ 0x104f1cae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads setting id 0xa4 from the working copy for the mode indicated by the object's
 *   field at offset 0xc.
 * summary:
 *   Dereferences param_1+0xc to obtain a mode/context index and passes it as the first
 *   argument to setting_get with the fixed setting id 0xa4. Returns the value read by
 *   setting_get. No other side effects are visible in the pseudocode.
 * @end */

uint32_t get_setting_0xa4(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xa4);
  return uVar1;
}

/* @k10d get_setting_0xc4 @ 0x104f1cc2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xc4(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc4);
  return uVar1;
}

/* @k10d get_setting_0xc5 @ 0x104f1cd6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xc5(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc5);
  return uVar1;
}

/* @k10d get_setting_0xc6 @ 0x104f1cea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xc6(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc6);
  return uVar1;
}

/* @k10d get_setting_199 @ 0x104f1cfe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_199(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),199);
  return uVar1;
}

/* @k10d get_setting_at_offset_0xbc @ 0x104f1d12
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads the setting at index 0xbc from the working copy pointed to by param_1+0xc.
 * summary:
 *   Dereferences param_1+0xc to obtain a pointer to a settings structure, then calls
 *   setting_get with index 0xbc to fetch a single setting value. Returns that value in r4.
 *   The specific meaning of setting 0xbc is not determinable from this code alone.
 * @end */

uint32_t get_setting_at_offset_0xbc(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xbc);
  return uVar1;
}

/* @k10d get_setting_200 @ 0x104f1d26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_200(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),200);
  return uVar1;
}

/* @k10d dispatch_event_with_two_objects_104f1d3a @ 0x104f1d3a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs two temporary objects, extracts a byte from one, and calls a dispatcher with
 *   event parameters.
 * summary:
 *   The function allocates two stack-based objects (cls_105a6abc and cls_105a6ef4) and
 *   initializes them using data from param_1. It calls cpucom_ae_info_get_field
 *   (virtual slot 2 of the first object) to retrieve a value, masks it to a byte, and
 *   passes it along with param_2, param_3, and pointers from param_4/param_5 to
 *   validate_and_lookup_pair. The temporary objects are then destroyed. The specific
 *   subsystem role is not determinable from the provided callees.
 * @end */

void dispatch_event_with_two_objects_104f1d3a(int param_1,uint param_2,int param_3,void *param_4,uint32_t param_5)

{
  uint32_t uVar1;
  uint uVar2;
  uint32_t *puVar3;
  uint32_t auStack_60[3];
  cls_105a6abc acStack_3c [5];
  cls_105a6ef4 acStack_28 [8];
  
  puVar3 = (uint32_t *)auStack_60;
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_3c));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_3c);
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_28));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_28);
  uVar1 = get_or_init_heap_block();
  uVar2 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_3c),0);
  *puVar3 = (uintptr_t)(param_4);
  puVar3[1] = param_5;
  puVar3[2] = (uintptr_t)(acStack_28);
  validate_and_lookup_pair(uVar1,uVar2 & 0xff,param_2,param_3,(uint16_t *)*puVar3,(uint16_t *)puVar3[1],
               (int *)puVar3[2]);
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 2);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_3c),2);
  return;
}

/* @k10d dispatch_event_with_two_objects_104f1dd8 @ 0x104f1dd8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs two temporary objects from a context pointer and dispatches them to a
 *   handler with event parameters.
 * summary:
 *   The function allocates two stack-based objects (cls_105a6d8c and cls_105a6ef4) and
 *   initializes them using data from param_1+8. It retrieves a handler pointer via
 *   get_or_init_heap_block and a virtual method slot via
 *   cpucom_body_status_get_field. It then calls validate_and_lookup_pair, passing the
 *   handler, a masked byte from the virtual call, the original parameters, and the two
 *   object pointers. Finally, it deletes the temporary objects.
 * @end */

void dispatch_event_with_two_objects_104f1dd8(int param_1,uint param_2,int param_3,void *param_4,uint32_t param_5)

{
  uint32_t uVar1;
  uint uVar2;
  uint32_t *puVar3;
  uint32_t auStack_68[3];
  cls_105a6d8c acStack_44 [7];
  cls_105a6ef4 acStack_28 [8];
  
  puVar3 = (uint32_t *)auStack_68;
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_44));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_44);
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_28));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_28);
  uVar1 = get_or_init_heap_block();
  uVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_44), 0x2e);
  *puVar3 = (uintptr_t)(param_4);
  puVar3[1] = param_5;
  puVar3[2] = (uintptr_t)(acStack_28);
  validate_and_lookup_pair(uVar1,uVar2 & 0xff,param_2,param_3,(uint16_t *)*puVar3,(uint16_t *)puVar3[1],
               (int *)puVar3[2]);
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 2);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_44), 2);
  return;
}

/* @k10d query_object_property_via_temp_104f1e76 @ 0x104f1e76
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to it, and returns the low
 *   byte of a virtual method call.
 * summary:
 *   The function allocates a stack-based object of class cls_105a6abc. It calls
 *   cpucom_status_get_pkt_c with the value at param_1+8 and the new object, likely
 *   initializing or linking them. It then invokes virtual slot 2
 *   (cpucom_ae_info_get_field) on the temporary object with an argument of 5,
 *   cleans up the object, and returns the result masked to 8 bits.
 * @end */

uint query_object_property_via_temp_104f1e76(int param_1)

{
  uint uVar1;
  cls_105a6abc acStack_1c [5];
  
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  uVar1 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),5);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  return uVar1 & 0xff;
}

/* @k10d query_object_via_temp_buffer_104f1ec2 @ 0x104f1ec2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, then calls
 *   virtual slot 2 with argument 1 and returns the low byte of the result.
 * summary:
 *   Allocates a stack object via cpucom_ae_info_new. Calls cpucom_status_get_pkt_c
 *   with the value at param_1+8 and the new object. Calls virtual slot 2
 *   (cpucom_ae_info_get_field) on the object with argument 1, deletes the object,
 *   and returns the result masked to 8 bits. The specific subsystem role is not
 *   determinable from the provided callees.
 * @end */

uint query_object_via_temp_buffer_104f1ec2(int param_1)

{
  uint uVar1;
  cls_105a6abc acStack_1c [5];
  
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  uVar1 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),1);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  return uVar1 & 0xff;
}

/* @k10d query_object_byte_property_104f1f0e @ 0x104f1f0e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to it, and returns a byte
 *   from a virtual call.
 * summary:
 *   The function allocates a temporary instance of cls_105a6d8c on the stack. It calls
 *   cpucom_status_get_pkt_b with a pointer derived from param_1 (offset 8) and the
 *   temporary object. It then invokes virtual slot 2 of the temporary object with an
 *   argument of 0x2f (47), cleans up the temporary object, and returns the low 8 bits of
 *   the result. The specific camera subsystem is not identifiable from the provided
 *   pseudocode and callees.
 * @end */

uint query_object_byte_property_104f1f0e(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2f);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}

/* @k10d build_and_send_sensor_config @ 0x104f1f5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs a 20-byte configuration packet from two object instances and passes it to a
 *   transmission function.
 * summary:
 *   The function instantiates two objects (cls_105a6abc and cls_105a6cfc) and populates a
 *   local 20-byte buffer with specific fields extracted from them via virtual method calls
 *   (slots 2, 3, 4 of the first and slots 1, 2, 3 of the second). It then calls
 *   dispatch_rtos_call_with_conditional_args with this buffer and a parameter, likely to
 *   send the configuration to a peripheral or companion chip. The objects are destroyed
 *   before returning the result of the transmission call.
 * @end */

uint32_t build_and_send_sensor_config(int param_1,uint param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  uint8_t *puVar9;
  uint16_t *puVar9_h;
  uint32_t auStack_a4[5];
  cls_105a6abc acStack_68 [5];
  cls_105a6cfc acStack_54 [19];
  
  puVar9 = (uint8_t *)auStack_a4;
  
  puVar9_h = (uint16_t *)auStack_a4;
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_68));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_68);
  uVar1 = get_setting_0xb2(param_1);
  uVar2 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_68),0x10);
  iVar3 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_68),0x12);
  iVar4 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_68),0x13);
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_54);
  iVar5 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x29);
  iVar6 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  iVar7 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 8);
  uVar8 = get_or_init_heap_block();
  puVar9[3] = (char)iVar3;
  puVar9[7] = (char)iVar5;
  puVar9[0xb] = (char)iVar6;
  ((int16_t *)puVar9_h)[7] = (short)iVar7;
  puVar9[0x13] = (char)iVar4;
  uVar1 = dispatch_rtos_call_with_conditional_args(uVar8,param_2,uVar1,uVar2 & 0xff,puVar9[3],puVar9[7],puVar9[0xb],
                       puVar9_h[7],puVar9[0x13]);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_68),2);
  return uVar1;
}

/* @k10d query_object_via_temp_buffer_104f2056 @ 0x104f2056
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a field from param_1, and
 *   returns the low byte of a virtual call result.
 * summary:
 *   The function allocates a stack object via cpucom_ae_info_new, calls
 *   cpucom_status_get_pkt_c with the value at param_1+8 and the new object, then
 *   invokes virtual slot 2 (cpucom_ae_info_get_field) on the object with argument
 *   3. It deletes the temporary object and returns the low 8 bits of the virtual call's
 *   return value. The specific camera subsystem is not identifiable from the provided
 *   pseudocode and callees.
 * @end */

uint query_object_via_temp_buffer_104f2056(int param_1)

{
  uint uVar1;
  cls_105a6abc acStack_1c [5];
  
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  uVar1 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),3);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  return uVar1 & 0xff;
}

/* @k10d query_object_byte_property_104f20a2 @ 0x104f20a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns a byte from
 *   a virtual call.
 * summary:
 *   The function allocates a temporary instance of cls_105a6d8c on the stack. It calls
 *   cpucom_status_get_pkt_b with the value at offset 8 of param_1 and the new object. It
 *   then invokes virtual slot 2 of the object (cpucom_body_status_get_field) with
 *   argument 0x31, masks the result to a byte, and deletes the temporary object before
 *   returning the value.
 * @end */

uint query_object_byte_property_104f20a2(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x31);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xff;
}

/* @k10d query_object_property_as_short @ 0x104f20ee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a field from param_1, and
 *   returns a 16-bit result.
 * summary:
 *   The function allocates a stack object via cpucom_body_status_new. It calls
 *   cpucom_status_get_pkt_b with a pointer from param_1+8 and the new object. It then
 *   invokes virtual slot 2 (cpucom_body_status_get_field) on the object with argument
 *   10, deletes the object, and returns the lower 16 bits of the result.
 * @end */

uint query_object_property_as_short(int param_1)

{
  uint uVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 10);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar1 & 0xffff;
}

/* @k10d get_setting_0xc2 @ 0x104f213a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xc2(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc2);
  return uVar1;
}

/* @k10d read_setting_by_mode_flag @ 0x104f214e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a setting index (0x50 or 0x160) based on repeated calls to
 *   check_object_property_43 and reads it via setting_get.
 * summary:
 *   The function calls check_object_property_43(param_1) up to twice to determine a setting
 *   ID: if the first call returns 0 it uses 0x50, otherwise if a second call returns non-
 *   zero it uses 0x160, else it keeps 0. It then reads the setting at that index using
 *   setting_get with a value from *(param_1 + 0xc). The role of check_object_property_43 is
 *   unknown, so the camera subsystem is not determinable.
 * @end */

__attribute__((noinline, noipa)) uint32_t read_setting_by_mode_flag(int param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    iVar2 = 0x50;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar2 = 0x160;
    }
  }
  /* stock returns this call's result (it is the last call; r4 untouched after it) */
  return setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar2);
}

/* @k10d get_setting_by_mode_flag_104f2180 @ 0x104f2180
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_by_mode_flag_104f2180(int param_1)

{
  int extraout_r4;
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  extraout_r4 = read_setting_by_mode_flag(param_1);
  iVar3 = 0;
  if (extraout_r4 == 1) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x55;
      goto LAB_104f21ca;
    }
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x165;
      goto LAB_104f21ca;
    }
  }
  if (extraout_r4 == 0) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x58;
    }
    else {
      uVar1 = check_object_property_43(param_1);
      if (uVar1 != 0) {
        iVar3 = 0x168;
      }
    }
  }
LAB_104f21ca:
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d get_setting_by_mode_flag_104f21dc @ 0x104f21dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_by_mode_flag_104f21dc(int param_1)

{
  int extraout_r4;
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  extraout_r4 = read_setting_by_mode_flag(param_1);
  iVar3 = 0;
  if (extraout_r4 == 1) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x56;
      goto LAB_104f2226;
    }
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x166;
      goto LAB_104f2226;
    }
  }
  if (extraout_r4 == 0) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x59;
    }
    else {
      uVar1 = check_object_property_43(param_1);
      if (uVar1 != 0) {
        iVar3 = 0x169;
      }
    }
  }
LAB_104f2226:
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d get_setting_by_mode_flag_104f2238 @ 0x104f2238
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t get_setting_by_mode_flag_104f2238(int param_1)

{
  int extraout_r4;
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  extraout_r4 = read_setting_by_mode_flag(param_1);
  iVar3 = 0;
  if (extraout_r4 == 1) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x57;
      goto LAB_104f2282;
    }
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x167;
      goto LAB_104f2282;
    }
  }
  if (extraout_r4 == 0) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x5a;
    }
    else {
      uVar1 = check_object_property_43(param_1);
      if (uVar1 != 0) {
        iVar3 = 0x16a;
      }
    }
  }
LAB_104f2282:
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d query_object_property_byte_104f2294 @ 0x104f2294
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, queries a property via virtual call, and returns a byte-
 *   sized result.
 * summary:
 *   Allocates a stack-based instance of cls_105a6d8c. Calls cpucom_status_get_pkt_b with a
 *   pointer from param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_body_status_get_field) with argument 0x1b to retrieve a value. Passes
 *   this value (masked to 8 bits) to map_mode_code_to_index_1045b5a6 along with the result
 *   of get_or_init_heap_block. Cleans up the temporary object and returns the final result.
 * @end */

uint32_t query_object_property_byte_104f2294(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1b);
  uVar2 = get_or_init_heap_block();
  uVar2 = map_mode_code_to_index_1045b5a6(uVar2,uVar1 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar2;
}

/* @k10d select_setting_id_by_probe @ 0x104f22f4
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls check_object_property_43 twice on param_1 to pick a setting ID (0x54 or 0x164)
 *   and reads it via setting_get.
 * summary:
 *   Invokes check_object_property_43(param_1); if the first call returns 0 it uses setting
 *   ID 0x54, otherwise it calls check_object_property_43 again and uses 0x164 if that
 *   second call is non-zero, else 0x54. It then reads the chosen setting from the object at
 *   *(param_1+0xc) using setting_get. The role of check_object_property_43 and the meaning
 *   of IDs 0x54/0x164 are not established, so no camera subsystem is assumed.
 * @end */

uint32_t select_setting_id_by_probe(int param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    iVar2 = 0x54;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar2 = 0x164;
    }
  }
  return setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar2);
}

/* @k10d get_setting_with_fallback @ 0x104f2326
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads a setting value using a fallback ID determined by two calls to an unknown helper.
 * summary:
 *   Calls check_object_property_43 twice with param_1 to determine an index (0x52 or
 *   0x162). Uses the value at param_1+0xc as the first argument to setting_get along with
 *   the determined index. Returns the result of setting_get.
 * @end */

uint32_t get_setting_with_fallback(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    iVar3 = 0x52;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x162;
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d read_setting_by_id @ 0x104f2358
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls check_object_property_43 twice to select a setting ID (0x53 or 0x163) and reads
 *   it via setting_get.
 * summary:
 *   The function invokes check_object_property_43(param_1) to obtain a value. If the first
 *   call returns 0, it uses setting ID 0x53; otherwise it calls check_object_property_43
 *   again, and if that also returns non-zero, it uses setting ID 0x163. It then reads the
 *   selected setting from the object at param_1+0xc using setting_get. The specific camera
 *   subsystem is not identifiable from the available information.
 * @end */

uint32_t read_setting_by_id(int param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    iVar2 = 0x53;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar2 = 0x163;
    }
  }
  return setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar2);
}

/* @k10d check_object_property_value @ 0x104f2390
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a parameter, and checks if a
 *   virtual method returns 1.
 * summary:
 *   The function allocates a temporary instance of cls_105a6d8c on the stack. It calls
 *   cpucom_status_get_pkt_b with a value from param_1+8 and the temporary object. It then
 *   invokes virtual slot 2 (cpucom_body_status_get_field) on the temporary object
 *   with argument 0x2d (45). Finally, it deletes the temporary object and returns true if
 *   the virtual method returned 1.
 * @end */

bool check_object_property_value(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2d);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return iVar1 == 1;
}

/* @k10d check_string_length_equals_30 @ 0x104f23e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs a string object from a pointer, checks if its length is 30, and returns true
 *   if it is.
 * summary:
 *   The function allocates a temporary object on the stack using cpucom_button_status_new. It
 *   initializes this object with a value from param_1+8 via cpucom_status_get_pkt_a. It
 *   then calls an unknown function at 0x10460cd4 with the object and the constant 0x1e (30)
 *   to retrieve a value, likely a length or comparison result. Finally, it cleans up the
 *   temporary object and returns true if the retrieved value is 0.
 * @end */

bool check_string_length_equals_30(int param_1)

{
  int iVar1;
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_button_status_has_field((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (int)(0x1e));
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return iVar1 == 0;
}

/* @k10d forward_two_fields_to_helper_104f243e @ 0x104f243e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Passes two 32-bit fields from a struct (offsets 0x20 and 0xc) to a single helper
 *   function.
 * summary:
 *   The function reads two undefined4 values from the object pointed to by param_1 at
 *   offsets 0x20 and 0xc, then calls call_single_helper_with_two_args_104baeec with them as
 *   its first and second arguments. It performs no other operations and returns void. The
 *   role of the helper and the struct fields is not determinable from the available
 *   information.
 * @end */

void forward_two_fields_to_helper_104f243e(int param_1)

{
  cpucom_cam_ctrl_apply_setting_deps_wrap((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)), (char *)(*(uint32_t *)(param_1 + 0xc)));
  return;
}

/* @k10d debug_mode_wrapper @ 0x104f2456
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed query_debug_mode_flag)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Retrieves a boolean flag from a singleton object after initializing a specific sub-
 *   component.
 * summary:
 *   Calls nv_settings_subsystem_get_instance to obtain a pointer to a singleton or context object. It then
 *   calls nv_settings_mgr_get_module on the second field of that object with an argument of 3,
 *   likely initializing or resetting a specific state. Finally, it calls
 *   return_sram_address_10435ae4 to get another object and debug_flag_reader_0x1c to read a
 *   boolean value from it, which is returned. The caller context suggests this checks a
 *   debug or system parameter flag.
 * @end */

/* DEBUG_MODE query wrapper: singleton->array[3]->transform 0x10435ae4->reader; RETURN = reader's
   return. Gate behind all 8 debug gate sites. */

uint debug_mode_wrapper(void)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),3);
  iVar1 = return_sram_address_10435ae4();
  bVar2 = debug_flag_reader_0x1c(iVar1);
  return (uint)bVar2;
}

/* @k10d query_object_property_via_temp_104f2482 @ 0x104f2482
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns the result
 *   of a virtual call on that object.
 * summary:
 *   The function calls an unknown initializer, constructs a temporary instance of
 *   cls_105a6eac on the stack, and passes the value at offset 8 of param_1 to
 *   cpucom_status_get_pkt_at. It then invokes virtual slot 3 of the
 *   temporary object with an argument of 4, stores the result, destroys the temporary
 *   object, and returns the result. The specific camera subsystem or data meaning is not
 *   determinable from the provided pseudocode and callees.
 * @end */

uint32_t query_object_property_via_temp_104f2482(int param_1)

{
  uint32_t uVar1;
  cls_105a6eac cStack_10;
  
  console_trace_enter_noop(0);
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  uVar1 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 4);
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return uVar1;
}

/* @k10d check_object_property_e @ 0x104f24d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns whether
 *   virtual slot 2 with argument 0xe is non-zero.
 * summary:
 *   Allocates a stack instance of cls_105a6eac, calls
 *   cpucom_status_get_pkt_at with the value at param_1+8 and the new
 *   object, then invokes virtual method slot 2 (cpucom_status_at_pkt_get_field) with
 *   argument 0xe. The result is compared to zero and returned as a boolean, and the
 *   temporary object is deleted before returning. The specific camera subsystem is not
 *   identifiable from the available callees.
 * @end */

bool check_object_property_e(int param_1)

{
  int iVar1;
  cls_105a6eac cStack_10;
  
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0xe);
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return iVar1 != 0;
}

/* @k10d check_object_property_15 @ 0x104f2520
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns whether
 *   virtual slot 2 with arg 0xf equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6d8c and calls cpucom_status_get_pkt_b with the
 *   value at param_1+8 and the new object. It then invokes virtual method slot 2
 *   (cpucom_body_status_get_field) on the temporary object with argument 0xf, deletes
 *   the temporary object, and returns true if the result is exactly 1. The function acts as
 *   a predicate checking a specific property or state indicated by the constant 0xf.
 * @end */

bool check_object_property_15(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xf);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return iVar1 == 1;
}

/* @k10d query_object_property_via_temp_104f2570 @ 0x104f2570
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a field from param_1, and
 *   returns whether a virtual query equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6d8c, calls cpucom_status_get_pkt_b with
 *   *(param_1+8) and the new object, then invokes virtual slot 2
 *   (cpucom_body_status_get_field) with argument 0x10. Destroys the temporary object
 *   and returns true if the virtual call returned 1. The specific camera subsystem is not
 *   identifiable from the available callees.
 * @end */

bool query_object_property_via_temp_104f2570(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x10);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return iVar1 == 1;
}

/* @k10d get_setting_by_two_probe_flags @ 0x104f25c0
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a setting ID (0x5b or 0x16b) based on two calls to check_object_property_43,
 *   then reads that setting via setting_get.
 * summary:
 *   Calls check_object_property_43(param_1) twice; if the first call returns 0 it uses
 *   setting ID 0x5b, otherwise if the second call is non-zero it uses 0x16b, else 0. It
 *   then calls setting_get with the object field at param_1+0xc and the chosen ID,
 *   returning the result. The role of check_object_property_43 is unknown, so the camera
 *   subsystem is not determinable.
 * @end */

uint32_t get_setting_by_two_probe_flags(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    iVar3 = 0x5b;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x16b;
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d read_four_values_and_call_helper @ 0x104f25fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Extracts four values from a cls_105a6cfc object and passes them to a helper function.
 * summary:
 *   The function creates a temporary cls_105a6cfc object, initializes it with a value from
 *   param_1+8, and then reads four specific fields (at offsets 0x14, 0x36, 1, and 8) using
 *   the virtual method cpucom_lens_info_get_field. It then calls
 *   compute_exposure_value_from_table with these four values (truncated to bytes/shorts)
 *   and a value from get_or_init_heap_block, returning the result. The temporary object is
 *   deleted before returning.
 * @end */

int read_four_values_and_call_helper(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint32_t uVar5;
  uint16_t *puVar6_h;
  uint32_t auStack_6c[1];
  cls_105a6cfc acStack_54 [19];
  
  
  puVar6_h = (uint16_t *)auStack_6c;
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_54);
  uVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x14);
  uVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x36);
  uVar3 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  iVar4 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 8);
  uVar5 = get_or_init_heap_block();
  ((int16_t *)puVar6_h)[1] = (short)iVar4;
  iVar4 = compute_exposure_value_from_table(uVar5,uVar1 & 0xff,uVar2 & 0xff,uVar3 & 0xff,((int16_t *)puVar6_h)[1]);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  return iVar4;
}

/* @k10d get_setting_by_probe_result @ 0x104f269a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Selects a setting ID based on two calls to check_object_property_43 and reads that
 *   setting via setting_get.
 * summary:
 *   Calls check_object_property_43(param_1) twice; if the first call is zero it uses
 *   setting ID 0x32, otherwise if the second call is non-zero it uses 0x15a, else 0. It
 *   then reads the setting at that ID from the object pointed to by *(param_1+0xc) using
 *   setting_get and returns the value. The meaning of check_object_property_43 and the
 *   specific settings 0x32/0x15a are not established, so no camera subsystem is inferred.
 * @end */

uint32_t get_setting_by_probe_result(int param_1)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    iVar3 = 0x32;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x15a;
    }
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}

/* @k10d set_setting_from_probe_result @ 0x104f26d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads a value via check_object_property_43 twice and writes 0x32 or 0x15a into a
 *   settings field.
 * summary:
 *   Calls check_object_property_43(param_1) to obtain a status/value. If the first call
 *   returns 0, it sets the result to 0x32; otherwise it calls check_object_property_43
 *   again and, if that is non-zero, sets the result to 0x15a. Finally, it calls setting_set
 *   to store this computed value into the settings block at offset 0xc of param_1, using
 *   param_2 as the setting identifier.
 * @end */

void set_setting_from_probe_result(int param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  uVar1 = check_object_property_43(param_1);
  if (uVar1 == 0) {
    uVar2 = 0x32;
  }
  else {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      uVar2 = 0x15a;
    }
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),uVar2,param_2);
  return;
}

/* @k10d read_setting_0xa9 @ 0x104f271a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads setting id 0xa9 from the working copy using the sub-block pointer at offset 0xc
 *   of the passed object.
 * summary:
 *   The function dereferences param_1 + 0xc to obtain a pointer and passes it as the first
 *   argument to setting_get along with the constant 0xa9. It performs no other operations
 *   and returns void. The meaning of setting id 0xa9 is not determinable from the
 *   pseudocode alone.
 * @end */

void read_setting_0xa9(int param_1)

{
  setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xa9);
  return;
}

/* @k10d set_flag_at_offset_0x10 @ 0x104f272e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a boolean derived from param_2 into the field at offset 0x10 of the object in
 *   param_1.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes it, along with the constant 0x14
 *   and the non-zero test of param_2, to cpucom_status_ctx_set_field. It acts as a thin setter
 *   for a specific field within a structure. The role of cpucom_status_ctx_set_field is
 *   unknown, so the specific meaning of the field at 0x10 cannot be determined.
 * @end */

void set_flag_at_offset_0x10(int param_1,int param_2)

{
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), 0x14,param_2 != 0);
  return;
}

/* @k10d check_object_flag_at_offset_0x14 @ 0x104f274c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns true if a helper reports value 1 for the field at offset 0x10 of the given
 *   object.
 * summary:
 *   Reads the 32-bit field at param_1 + 0x10 and passes it to cpucom_status_ctx_get_field
 *   with a second argument of 0x14. The result is compared to 1 and returned as a boolean.
 *   The role of cpucom_status_ctx_get_field and the meaning of the 0x14 argument are
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

bool check_object_flag_at_offset_0x14(int param_1)

{
  int iVar1;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), 0x14);
  return iVar1 == 1;
}

/* @k10d check_setting_0xbb_is_one @ 0x104f276a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0xbb_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xbb);
  return iVar1 == 1;
}

/* @k10d query_object_via_temp_buffer_104f2788 @ 0x104f2788
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, calls virtual
 *   slot 2 with arg 1, and returns the low byte of the result.
 * summary:
 *   Allocates a stack object via cpucom_lens_info_new, calls cpucom_status_get_pkt_fh with
 *   *(param_1+8) and the new object, then invokes virtual method slot 2
 *   (cpucom_lens_info_get_field) on that object with argument 1. The object is
 *   destroyed via cpucom_lens_info_delete, and the low 8 bits of the virtual call's return
 *   value are returned to the caller. The role of the underlying data or subsystem is not
 *   determinable from the pseudocode alone.
 * @end */

uint query_object_via_temp_buffer_104f2788(int param_1)

{
  uint uVar1;
  cls_105a6cfc acStack_54 [19];
  
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_54);
  uVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  return uVar1 & 0xff;
}

/* @k10d check_setting_0xd2_is_one @ 0x104f27d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

bool check_setting_0xd2_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xd2);
  return iVar1 == 1;
}

/* @k10d check_string_length_limit @ 0x104f27f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary string object from a field in param_1 and checks if its length
 *   equals 0x22.
 * summary:
 *   Allocates a temporary object via cpucom_button_status_new, initializes it using
 *   cpucom_status_get_pkt_a with a pointer from param_1+8, and calls a virtual method at
 *   0x10460cd4 with argument 0x22. Returns true if the method returns 0. The specific role
 *   of the string or the 0x22 limit is not determinable from the provided context.
 * @end */

bool check_string_length_limit(int param_1)

{
  int iVar1;
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_button_status_has_field((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (int)(0x22));
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return iVar1 == 0;
}

/* @k10d get_setting_99 @ 0x104f2840
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_99(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),99);
  return uVar1;
}

/* @k10d FUN_104f2854 @ 0x104f2854
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 174 bytes)
 * unit: 256_debug_menu_settings (address-natural: after get_setting_99 0x104f2840)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104f2854(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 8;
    break;
  case 1:
    uVar1 = 10;
    break;
  case 2:
    uVar1 = 0xc;
    break;
  case 3:
    uVar1 = 0xf;
    break;
  case 4:
    uVar1 = 0x12;
    break;
  case 5:
    uVar1 = 0x14;
    break;
  case 6:
    uVar1 = 0x18;
    break;
  case 7:
    uVar1 = 0x1c;
    break;
  case 8:
    uVar1 = 0x1e;
    break;
  case 9:
    uVar1 = 0x23;
    break;
  case 10:
    uVar1 = 0x28;
    break;
  case 0xb:
    uVar1 = 0x2b;
    break;
  case 0xc:
    uVar1 = 0x32;
    break;
  case 0xd:
    uVar1 = 0x37;
    break;
  case 0xe:
    uVar1 = 0x41;
    break;
  case 0xf:
    uVar1 = 0x46;
    break;
  case 0x10:
    uVar1 = 0x4d;
    break;
  case 0x11:
    uVar1 = 0x55;
    break;
  case 0x12:
    uVar1 = 100;
    break;
  case 0x13:
    uVar1 = 0x78;
    break;
  case 0x14:
    uVar1 = 0x87;
    break;
  case 0x15:
    uVar1 = 0x96;
    break;
  case 0x16:
    uVar1 = 0xb4;
    break;
  case 0x17:
    uVar1 = 200;
    break;
  case 0x18:
    uVar1 = 0xfa;
    break;
  case 0x19:
    uVar1 = 300;
    break;
  case 0x1a:
    uVar1 = 0x15e;
    break;
  case 0x1b:
    uVar1 = 400;
    break;
  case 0x1c:
    uVar1 = 0x1c2;
    break;
  case 0x1d:
    uVar1 = 500;
    break;
  case 0x1e:
    uVar1 = 0x226;
    break;
  case 0x1f:
    uVar1 = 600;
    break;
  case 0x20:
    uVar1 = 700;
    break;
  case 0x21:
    uVar1 = 800;
  default:
    break;
  }
  return uVar1;
}

