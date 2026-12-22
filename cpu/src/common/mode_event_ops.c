/*
 * #213 ModeEventOps (45 mode/event state helpers from 120_/121_/122_): clean Phase-A consolidation
 * Consolidated from 120_sr_menu_driver, 121_menu_item_state, 122_menu_state_manager (45 functions).
 * VA range: 0x10433cee..0x10434d94.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_ops.h"
#include "camera_settings_store.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"
#include "capture_param_mgr.h"
#include "ae_settings_mgr_277.h"
#include "cpucom_cam_ctrl.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "mode_event_mgr.h"
#include "service_ctrl_mgr.h"
#include "service_ctrl.h"
#include "factory_test_host_mgr.h"
#include "factory_test_host.h"
#include "display_sync_init_125.h"
#include "rtos_event_flag.h"
#include "cpucom_fwinfo_channel.h"
#include "cpucom_status_ctx.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_body_status.h"
#include "cpucom_status_at_pkt.h"
#include "media_drive_mgr.h"
#include "top_lcd_ctrl.h"
#include "top_lcd_subsystem.h"
#include "event_queue_mgr_285.h"
#include "mode_state_ops.h"
#include "event_state_router.h"

/* @k10d read_byte_at_offset_0x15 @ 0x10433cee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

__attribute__((noinline)) uint8_t read_byte_at_offset_0x15(int param_1)

{
  return *(uint8_t *)(param_1 + 0x15);
}

/* @k10d read_byte_at_offset_0x16 @ 0x10433cf4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

__attribute__((noinline)) uint8_t read_byte_at_offset_0x16(int param_1)

{
  return *(uint8_t *)(param_1 + 0x16);
}

/* @k10d FUN_10433cfa @ 0x10433cfa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 120_sr_menu_driver (address-natural: after read_byte_at_offset_0x16 0x10433cf4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10433cfa(int param_1)

{
  return *(uint8_t *)(param_1 + 0x17);
}

/* @k10d FUN_10433d00 @ 0x10433d00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 120_sr_menu_driver (address-natural: after read_byte_at_offset_0x16 0x10433cf4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10433d00(int param_1)

{
  return *(uint8_t *)(param_1 + 0x18);
}

/* @k10d check_setting_0x99_enabled @ 0x10433d06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

bool check_setting_0x99_enabled(int param_1)

{
  bool bVar2;
  int iVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x99);
  return iVar1 == 1;
}

/* @k10d check_setting_0x97_active @ 0x10433d46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and returns 1 if setting 0x97 is 1, 2, or
 *   3.
 * summary:
 *   The function takes an object pointer, calls an unknown helper on the sub-object at
 *   offset 0xc. If that helper returns true, it refreshes the settings working copy. It
 *   then reads setting ID 0x97 from the working copy and returns 1 if the value is 1, 2, or
 *   3, otherwise 0.
 * @end */

uint32_t check_setting_0x97_active(int param_1)

{
  bool bVar3;
  int iVar1;
  uint32_t uVar2;
  
  bVar3 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar3) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x97);
  if (((iVar1 == 1) || (iVar1 == 2)) || (iVar1 == 3)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d check_setting_0xd2_enabled @ 0x10433d8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

__attribute__((noinline)) bool check_setting_0xd2_enabled(int param_1)

{
  bool bVar2;
  int iVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xd2);
  return iVar1 == 1;
}

/* @k10d process_settings_event @ 0x10433dce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Handles a settings-related event by refreshing the working copy and dispatching a
 *   virtual command.
 * summary:
 *   Checks a condition on the settings object (param_1+0xc) and refreshes the working copy
 *   if true. Allocates a temporary object, initializes it with a value from param_1+0x30,
 *   and invokes virtual slot 2 on param_2 with argument 0x1e. Based on the result, it may
 *   call check_setting_0xd2_enabled or invoke the virtual slot again with argument 0x22,
 *   checking the return value of cpucom_lens_info_get_field (slot 2 of the temp
 *   object) for specific states (1 or 2). Returns 1 if the event was successfully
 *   processed/acknowledged, 0 otherwise.
 * @end */

/* WARNING: Instruction at (ram,0x10433e6a) overlaps instruction at (ram,0x10433e68)
    */

uint32_t process_settings_event(int param_1,int *param_2)

{
  bool bVar2;
  int iVar1;
  uint32_t uVar3;
  cls_105a6cfc acStack_54 [19];
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  uVar3 = 0;
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x30)),acStack_54);
  iVar1 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x1e);
  if (iVar1 != 0) {
    iVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
    if ((iVar1 == 0) && (iVar1 = check_setting_0xd2_enabled(param_1), iVar1 != 0)) {
      uVar3 = 1;
    }
    else {
      iVar1 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x22);
      if (((iVar1 != 0) || (iVar1 = check_setting_0xd2_enabled(param_1), iVar1 != 0)) &&
         ((iVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1), iVar1 == 1 ||
          (iVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1), iVar1 == 2)))) {
        uVar3 = 1;
      }
    }
  }
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  return uVar3;
}

/* @k10d check_setting_0x9e_enabled @ 0x10433ea2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

bool check_setting_0x9e_enabled(int param_1)

{
  bool bVar2;
  int iVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x9e);
  return iVar1 == 1;
}

/* @k10d call_subroutine_with_offset_0x34 @ 0x10433ee2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from offset 0x34 of the object pointed to by param_1 and passes it
 *   as an argument to init_and_start_timer_object.
 * summary:
 *   This is a one-line wrapper function. It dereferences the pointer in param_1, adds 0x34
 *   to it, loads the 32-bit value at that address, and passes it as the sole argument to
 *   the callee init_and_start_timer_object. The return value of the callee is ignored.
 *   Without knowledge of what init_and_start_timer_object does or what the structure at
 *   param_1 represents, the specific camera subsystem role cannot be determined.
 * @end */

void call_subroutine_with_offset_0x34(int param_1)

{
  init_and_start_timer_object(*(uint32_t *)(param_1 + 0x34));
  return;
}

/* @k10d call_helper_on_field_0x34 @ 0x10433ef4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at offset 0x34 of the object in param_1 and passes it to
 *   init_and_check_object.
 * summary:
 *   Single-statement wrapper that dereferences param_1 + 0x34 and forwards the result as
 *   the sole argument to init_and_check_object. No other side effects, no return value
 *   used. The role of init_and_check_object and the meaning of the 0x34 field are unknown,
 *   so no camera-subsystem term is applied.
 * @end */

void call_helper_on_field_0x34(int param_1)

{
  init_and_check_object(*(uint32_t *)(param_1 + 0x34));
  return;
}

/* @k10d power_off_save_settings @ 0x10433f06
 * name: verified (structural evidence: emulator: runs on transition 3; flash driver erases sector 0x10004000 and programs the 0x344-byte block)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Power-off step (mode transition 3): saves the settings blocks to program flash
 *   (0x10483678 -> 0x10004000, 0x1048376c -> 0x10005000), bracketed by a busy indicator.
 * summary:
 *   VERIFIED: emulator: runs on transition 3; flash driver erases sector 0x10004000 and
 *   programs the 0x344-byte block
 * @end */

void power_off_save_settings(int param_1)

{
  int iVar1;
  
  cpucom_cam_ctrl_dispatch_ctx_req((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),0,1,1);
  initialize_settings_block(*(uint32_t *)(param_1 + 0x10));
  iVar1 = nv_settings_subsystem_get_instance();
  iVar1 = *(int *)(iVar1 + 4);
  nv_settings_mgr_save_block0((NvSettingsMgr *)(uintptr_t)iVar1);
  nv_settings_mgr_save_block1((NvSettingsMgr *)(uintptr_t)iVar1);
  cpucom_cam_ctrl_dispatch_ctx_req((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),0,0,1);
  return;
}

/* @k10d toggle_flag_and_call_handler_10433f62 @ 0x10433f62
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Sets a flag on an object, calls a handler with a related value, then clears the flag.
 * summary:
 *   The function writes the value 1 to a field at offset 0x28 of the object in param_1 via
 *   dispatch_context_request. It then obtains a pointer from nv_settings_subsystem_get_instance and passes
 *   the value at offset 4 of that pointer to nv_settings_mgr_save_modules.
 *   Finally, it writes 0 to the same field at offset 0x28 via dispatch_context_request,
 *   effectively bracketing the handler call with a set/clear operation on the object's
 *   state.
 * @end */

void toggle_flag_and_call_handler_10433f62(int param_1)

{
  int iVar1;
  
  cpucom_cam_ctrl_dispatch_ctx_req((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),0,1,1);
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_save_modules(*(NvSettingsMgr **)(iVar1 + 4));
  cpucom_cam_ctrl_dispatch_ctx_req((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),0,0,1);
  return;
}

/* @k10d call_helper_on_struct_field_10433fa6 @ 0x10433fa6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_reset_block0.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer, dereferences offset +4 of
 *   that pointer, and passes the resulting 32-bit value as the sole argument to
 *   nv_settings_mgr_reset_block0. No other side effects or state modifications are
 *   visible in the pseudocode. The caller is dispatch_power_off_steps.
 * @end */

void call_helper_on_struct_field_10433fa6(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_reset_block0(*(NvSettingsMgr **)(iVar1 + 4));
  return;
}

/* @k10d call_helper_on_struct_field_10433fc0 @ 0x10433fc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from nv_settings_subsystem_get_instance and passes its second field to
 *   nv_settings_mgr_validate_block0.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer, dereferences the pointer at
 *   offset +4, and passes that value as an argument to
 *   nv_settings_mgr_validate_block0. It acts as a thin wrapper or dispatcher that
 *   routes a specific object field to another routine. No camera-specific subsystem
 *   behavior is evident from the available pseudocode or callee names.
 * @end */

void call_helper_on_struct_field_10433fc0(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_validate_block0(*(void **)(iVar1 + 4));
  return;
}

/* @k10d call_helper_on_struct_field_10433fda @ 0x10433fda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_load_block0.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer (stored in iVar1). It then
 *   dereferences the pointer at offset +4 and passes that 32-bit value as an argument to
 *   nv_settings_mgr_load_block0. No other side effects or global state modifications
 *   are visible in the pseudocode.
 * @end */

void call_helper_on_struct_field_10433fda(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_load_block0(*(NvSettingsMgr **)(iVar1 + 4));
  return;
}

/* @k10d call_helper_on_struct_field_10433ff4 @ 0x10433ff4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from service_ctrl_mgr_get_instance and passes its second
 *   word to deactivate_app_mode_context.
 * summary:
 *   The function calls service_ctrl_mgr_get_instance to obtain a base pointer. It
 *   then dereferences the pointer at offset +4 and passes that value as an argument to
 *   deactivate_app_mode_context. No other side effects or global writes are visible in the
 *   pseudocode.
 * @end */

void call_helper_on_struct_field_10433ff4(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  svc_usr_dat_clear_reset_all((ServiceCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)));
  return;
}

/* @k10d call_helper_on_struct_field_1043400e @ 0x1043400e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_reset_modules.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer (iVar1). It then
 *   dereferences the pointer at offset +4 and passes that 32-bit value as the sole argument
 *   to nv_settings_mgr_reset_modules. No other side effects or global state
 *   modifications are visible in the pseudocode.
 * @end */

void call_helper_on_struct_field_1043400e(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_reset_modules(*(NvSettingsMgr **)(iVar1 + 4));
  return;
}

/* @k10d call_helper_on_struct_field_10434028 @ 0x10434028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_validate_modules.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer (iVar1). It then
 *   dereferences the pointer at offset +4 and passes that 32-bit value as the sole argument
 *   to nv_settings_mgr_validate_modules. No other side effects or state modifications are
 *   visible in the pseudocode.
 * @end */

void call_helper_on_struct_field_10434028(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_validate_modules(*(NvSettingsMgr **)(iVar1 + 4));
  return;
}

/* @k10d call_helper_on_struct_field_10434042 @ 0x10434042
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_load_modules.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer, dereferences the offset 4
 *   field of that structure, and passes the resulting value as an argument to
 *   nv_settings_mgr_load_modules. No other side effects or global state
 *   modifications are visible in the pseudocode. The specific roles of the callees and the
 *   data structure are unknown.
 * @end */

void call_helper_on_struct_field_10434042(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_load_modules(*(NvSettingsMgr **)(iVar1 + 4));
  return;
}

/* @k10d get_byte_from_struct_field @ 0x1043405c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a byte value from the second field of a structure returned by an unknown
 *   helper.
 * summary:
 *   Calls factory_test_host_mgr_get_instance to obtain a pointer to a structure. It then
 *   accesses the second field of that structure (offset +4) and passes it to
 *   factory_test_host_check_pin, which returns a byte value. This byte is returned as the
 *   function's result. The specific subsystem or data type is not identifiable from the
 *   provided pseudocode and unknown callees.
 * @end */

uint get_byte_from_struct_field(void)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = (uint32_t)(uintptr_t)factory_test_host_mgr_get_instance();
  bVar2 = factory_test_host_check_pin((FactoryTestHost *)(uintptr_t)(*(void **)(iVar1 + 4)));
  return (uint)bVar2;
}

/* @k10d call_helper_on_struct_field_10434076 @ 0x10434076
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a struct pointer and invokes a helper on its second field.
 * summary:
 *   Calls factory_test_host_mgr_get_instance to obtain a pointer, then dereferences the
 *   second word (offset +4) of that structure and passes it as the sole argument to
 *   factory_test_host_trigger_and_wait. No other side effects are visible in the pseudocode.
 * @end */

void call_helper_on_struct_field_10434076(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = (uint32_t)(uintptr_t)factory_test_host_mgr_get_instance();
  factory_test_host_trigger_and_wait((FactoryTestHost *)(uintptr_t)(*(void **)(iVar1 + 4)));
  return;
}

/* @k10d check_first_run_flags @ 0x10434090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

uint32_t check_first_run_flags(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = camera_settings_store_is_init_magic_08((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)));
  iVar1 = check_and_update_state_flag(param_1,iVar1 == 0);
  if (iVar1 == 0) {
    iVar1 = first_run_flag_a_done((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)));
    if ((iVar1 == 0) || (iVar1 = first_run_flag_b_done((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc))), iVar1 == 0)) {
      uVar2 = 1;
    }
  }
  else {
    camera_settings_store_set_init_magic_08((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d init_object_and_check_field @ 0x104340f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x38 and conditionally calls twai_flg_obj based on a
 *   check of offset 0x20.
 * summary:
 *   The function takes a pointer to an object and calls eventflag_clr_flg on the field at
 *   offset 0x38 with argument 4. It then calls cpucom_fwinfo_channel_send using the field
 *   at offset 0x20 and the address at offset 4. If the result is non-zero, it calls
 *   twai_flg_obj on the field at offset 0x38 with arguments 4, 0, and _DAT_105a2af0. The
 *   specific roles of the object fields and the callees are not determinable from the
 *   provided information.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_object_and_check_field(void *param_1)

{
  int iVar1;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x38)), 4);
  iVar1 = cpucom_fwinfo_channel_send((CpucomFwInfoChannel *)(uintptr_t)((int *)(*(uint32_t *)((int)param_1 + 0x20))), (char *)((int)param_1 + 4));
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x38)), 4, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  return;
}

/* @k10d refresh_settings_and_propagate_mode @ 0x10434138
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */

void refresh_settings_and_propagate_mode(int param_1,int *param_2,int param_3)

{
  uint32_t uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  uVar3 = 0;
  uVar2 = 8;
  if (param_2 != (int *)0x0) {
    uVar1 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,5);
    set_two_flags_on_object_10435344(param_1,uVar1,0);
    resubmit_cpucom_context(param_1);
    uVar2 = (((vtbl_entry*)(*param_2))[7].fn)((int)((vtbl_entry*)(*param_2))[7].adj + (int)param_2,0x2e);
    uVar2 = uVar2 & 0xff;
    if (uVar2 == 0x12) {
      uVar3 = 1;
    }
  }
  refresh_settings_if_changed_104343d8(param_1);
  cpucom_cam_ctrl_clear_mode_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc),uVar3);
  apply_settings_and_dispatch(param_1,uVar2,0);
  *(char *)(param_1 + 0x50) = (char)uVar2;
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 0xe,param_3 == 0);
  resubmit_cpucom_context(param_1);
  return;
}

/* @k10d forward_two_fields_to_helper_104341e4 @ 0x104341e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Reads two 32-bit fields from a struct at offsets 0x28 and 0xc and passes them to a
 *   helper.
 * summary:
 *   The function takes a pointer in param_1, dereferences the 32-bit values at offsets 0x28
 *   and 0xc, and forwards them as the first and second arguments to
 *   write_five_settings_from_object. It performs no other operations and returns void. The
 *   role of the struct and the callee is not determinable from the available information.
 * @end */

__attribute__((noinline)) void forward_two_fields_to_helper_104341e4(int param_1)

{
  cpucom_cam_ctrl_write_five_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc));
  return;
}

/* @k10d apply_settings_change @ 0x104341fc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy and dispatches change notifications based on a mode
 *   parameter.
 * summary:
 *   The function first calls settings_refresh_working_copy to update the local settings
 *   block from the master. It then compares the current state at offset 0x50 with the new
 *   parameter (param_2). If the state differs, it calls
 *   refresh_settings_if_changed_104343d8 and sets a flag. It subsequently calls
 *   clear_setting_flag_0x60 and clear_settings_if_flag_set with the object pointer,
 *   settings pointer, and a flag indicating whether a change occurred. Finally, it calls
 *   forward_two_fields_to_helper_104341e4 and apply_settings_and_dispatch, and updates the
 *   state byte at offset 0x50 to the new parameter value.
 * @end */

void apply_settings_change(int param_1,int param_2,int param_3)

{
  bool bVar1;
  uint32_t uVar2;
  
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  bVar1 = false;
  if (param_2 == 0x12) {
    uVar2 = 1;
    if (*(char *)(param_1 + 0x50) != '\x12') {
      refresh_settings_if_changed_104343d8(param_1);
      bVar1 = true;
    }
LAB_10434234:
    if (!bVar1) goto LAB_1043424a;
  }
  else {
    uVar2 = 0;
    if (*(char *)(param_1 + 0x50) != '\x12') goto LAB_10434234;
  }
  cpucom_cam_ctrl_clear_flag_60((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc),uVar2);
LAB_1043424a:
  forward_two_fields_to_helper_104341e4(param_1);
  cpucom_cam_ctrl_clear_mode_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc),uVar2);
  apply_settings_and_dispatch(param_1,param_2,param_3);
  *(char *)(param_1 + 0x50) = (char)param_2;
  return;
}

/* @k10d update_mode_state_if_valid @ 0x10434272
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Validates a mode transition by checking state flags and updates the mode byte at offset
 *   0x50 if conditions are met.
 * summary:
 *   The function first calls cpucom_status_ctx_get_field multiple times with different
 *   arguments (2, 0x14, 0) to check the value at param_1+0x1c, aborting if specific
 *   conditions are not met. It then compares the current value at param_1+0x50 with param_2
 *   (0x12) to determine if a state change is needed. If a change is required, it calls
 *   refresh_settings_if_changed_104343d8, updates the byte at param_1+0x50, and invokes
 *   clear_setting_flag_0x60 and forward_two_fields_to_helper_104341e4 before returning the
 *   result of apply_settings_and_dispatch. The logic suggests a guarded state machine
 *   transition, possibly related to camera mode or status flags.
 * @end */

uint32_t update_mode_state_if_valid(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  bool bVar4;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(2));
  uVar3 = 0;
  if ((((iVar1 != 1) && (iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(0x14)), iVar1 != 1)) &&
      (iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(0)), iVar1 != 1)) &&
     (iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(0)), iVar1 != 4)) {
    uVar2 = 0;
    if ((*(char *)(param_1 + 0x50) == '\x12') && (param_2 != 0x12)) {
      uVar2 = 0;
      bVar4 = true;
    }
    else if ((*(char *)(param_1 + 0x50) == '\x12') || (param_2 != 0x12)) {
      bVar4 = false;
    }
    else {
      refresh_settings_if_changed_104343d8(param_1);
      uVar2 = 1;
      bVar4 = true;
    }
    *(char *)(param_1 + 0x50) = (char)param_2;
    uVar3 = 0;
    if (bVar4) {
      cpucom_cam_ctrl_clear_flag_60((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc),uVar2);
      forward_two_fields_to_helper_104341e4(param_1);
      uVar3 = apply_settings_and_dispatch(param_1,param_2,1);
    }
  }
  return uVar3;
}

/* @k10d apply_settings_and_dispatch @ 0x1043431c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy and dispatches a state change based on param_2.
 * summary:
 *   If param_3 is non-zero, calls process_mode_setting_updates with a flag of 1. It then
 *   calls settings_refresh_working_copy to copy the master settings block from the object
 *   at param_1+0xc. Finally, it calls guarded_call_with_lock_104ba4c0 with a boolean
 *   derived from param_2 == 0x12 and returns the result.
 * @end */

__attribute__((noinline)) uint32_t apply_settings_and_dispatch(int param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 != 0) {
    process_mode_setting_updates(param_1,1);
  }
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  cpucom_cam_ctrl_build_snapshot((CpucomCamCtrl *)(uintptr_t)(*(int *)(param_1 + 0x28)),*(void **)(param_1 + 0xc));
  uVar1 = cpucom_cam_ctrl_disp05_rx((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),param_2 == 0x12,1);
  return uVar1;
}

/* @k10d refresh_settings_if_dirty_10434368 @ 0x10434368
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Checks a settings object for changes and refreshes the working copy if needed, then
 *   notifies a dependent handler.
 * summary:
 *   The function takes an object pointer and calls camera_settings_store_is_dirty on the
 *   settings block at offset 0xc to determine if it has been modified. If the check returns
 *   true, it calls settings_refresh_working_copy to update the local working copy. Finally,
 *   it calls apply_setting_dependent_actions with a value from offset 0x28 and the settings
 *   pointer, likely to propagate the update or trigger a dependent action.
 * @end */

void refresh_settings_if_dirty_10434368(int param_1)

{
  bool bVar1;
  
  bVar1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  cpucom_cam_ctrl_apply_setting_deps((CpucomCamCtrl *)(uintptr_t)(*(int *)(param_1 + 0x28)),*(void **)(param_1 + 0xc));
  return;
}

/* @k10d refresh_settings_if_changed_104343a0 @ 0x104343a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Checks a settings object for changes and refreshes the working copy if modified, then
 *   notifies a dependent component.
 * summary:
 *   The function takes an object pointer and calls camera_settings_store_is_dirty on the
 *   sub-object at offset 0xc to determine if settings have changed. If true, it calls
 *   settings_refresh_working_copy to update the local working copy. Finally, it calls
 *   write_exposure_settings_from_object with the value at offset 0x28 and the settings sub-
 *   object, likely to propagate the update or trigger a UI refresh.
 * @end */

void refresh_settings_if_changed_104343a0(int param_1)

{
  bool bVar1;
  
  bVar1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  cpucom_cam_ctrl_write_exposure_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc));
  return;
}

/* @k10d refresh_settings_if_changed_104343d8 @ 0x104343d8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Checks a settings object for changes and refreshes the working copy if modified, then
 *   notifies a dependent component.
 * summary:
 *   The function takes an object pointer and calls camera_settings_store_is_dirty on the
 *   sub-object at offset 0xc to determine if settings have changed. If true, it calls
 *   settings_refresh_working_copy to update the local working copy. Finally, it calls
 *   copy_settings_per_mode with the value at offset 0x28 and the settings sub-object,
 *   likely to propagate the update or trigger a dependent action.
 * @end */

__attribute__((noinline)) void refresh_settings_if_changed_104343d8(int param_1)

{
  bool bVar1;
  
  bVar1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  cpucom_cam_ctrl_copy_mode_settings((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),*(uint32_t *)(param_1 + 0xc));
  return;
}

/* @k10d process_mode_setting_updates @ 0x10434410
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Reads or writes camera setting values into a mode object and persists them via
 *   setting_set.
 * summary:
 *   The function branches on param_2. If zero, it instantiates a cls_105a6d8c object,
 *   queries virtual slots 2 and 3 for specific indices, and writes a 5-byte status block
 *   into param_1 at offset 0x51. If non-zero, it reads byte triplets from param_1 offsets
 *   0x51 and 0x56, processes them via lookup_three_byte_table_entry_1045a78c, and calls
 *   setting_set to persist the results to indices 4, 7, 10, 300, 319, and 314. It clears
 *   the source flags after processing.
 * @end */

__attribute__((noinline)) void process_mode_setting_updates(int param_1,int param_2)

{
  struct {
    byte bStack_c;
    byte bStack_b;
    byte bStack_a;
    byte bStack_9;
  } _cfg_c;
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint32_t uVar9;
  uint8_t *puVar10;
  int *piVar11;
  uint8_t local_54 [12];
  cls_105a6d8c acStack_28 [7];
  piVar11 = (int *)local_54;
  if (param_2 == 0) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_28));
    cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x30)),acStack_28);
    uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 0);
    uVar4 = uVar4 & 0xff;
    if (((uVar4 != 0xf) && (uVar4 != 0xd)) && (uVar4 != 0xe)) {
      uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 0x2b);
      uVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 0xb);
      iVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 3);
      iVar7 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 0x29);
      iVar8 = cpucom_body_status_has_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 0x2a);
      if (iVar8 == 0) {
        uVar5 = uVar5 & 0xff;
      }
      else {
        uVar5 = 0xff;
      }
      puVar10 = (uint8_t *)(param_1 + 0x51 + (uVar4 & 0xff) * 5);
      puVar10[1] = (char)uVar5;
      puVar10[2] = (char)iVar6;
      puVar10[3] = (char)iVar7;
      *puVar10 = 1;
      _cfg_c.bStack_c = 0;
      iVar6 = cpucom_cam_ctrl_read_mode_table((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),uVar4 & 0xff,&_cfg_c.bStack_c);
      if ((iVar6 != 0) && (_cfg_c.bStack_c != uVar5)) {
        puVar10[4] = 1;
      }
    }
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_28), 2);
  }
  else {
    _cfg_c.bStack_b = 0;
    _cfg_c.bStack_a = 0;
    _cfg_c.bStack_9 = 0;
    uVar9 = get_or_init_heap_block();
    if ((*(char *)(param_1 + 0x51) != '\0') && (*(char *)(param_1 + 0x55) != '\0')) {
      bVar1 = *(byte *)(param_1 + 0x52);
      if (bVar1 == 0xff) {
        _cfg_c.bStack_b = 0;
        _cfg_c.bStack_a = 0;
        _cfg_c.bStack_9 = 0;
      }
      else {
        bVar2 = *(byte *)(param_1 + 0x53);
        bVar3 = *(byte *)(param_1 + 0x54);
        *piVar11 = (int)&_cfg_c.bStack_b;
        piVar11[1] = (int)&_cfg_c.bStack_9;
        piVar11[2] = (int)&_cfg_c.bStack_a;
        lookup_three_byte_table_entry_1045a78c(uVar9,(uint)bVar1,(uint)bVar3,(uint)bVar2,(uint8_t *)*piVar11,
                     (uint8_t *)piVar11[1],(uint8_t *)piVar11[2]);
      }
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),4,(uint)_cfg_c.bStack_b);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),7,(uint)_cfg_c.bStack_a);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),10,(uint)_cfg_c.bStack_9);
      *(uint8_t *)(param_1 + 0x55) = 0;
    }
    if ((*(char *)(param_1 + 0x56) != '\0') && (*(char *)(param_1 + 0x5a) != '\0')) {
      if (*(char *)(param_1 + 0x57) == 0xff) {
        _cfg_c.bStack_b = 0;
        _cfg_c.bStack_a = 0;
        _cfg_c.bStack_9 = 0;
      }
      else {
        bVar1 = *(byte *)(param_1 + 0x57);
        bVar2 = *(byte *)(param_1 + 0x58);
        bVar3 = *(byte *)(param_1 + 0x59);
        *piVar11 = (int)&_cfg_c.bStack_b;
        piVar11[1] = (int)&_cfg_c.bStack_9;
        piVar11[2] = (int)&_cfg_c.bStack_a;
        lookup_three_byte_table_entry_1045a78c(uVar9,(uint)bVar1,(uint)bVar3,(uint)bVar2,(uint8_t *)*piVar11,
                     (uint8_t *)piVar11[1],(uint8_t *)piVar11[2]);
      }
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),300,(uint)_cfg_c.bStack_b);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x12f,(uint)_cfg_c.bStack_a);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x132,(uint)_cfg_c.bStack_9);
      *(uint8_t *)(param_1 + 0x5a) = 0;
    }
  }
  return;
}

/* @k10d FUN_1043462c @ 0x1043462c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 120_sr_menu_driver (address-natural: after process_mode_setting_updates 0x10434410)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1043462c(int param_1)

{
  *(uint8_t *)(param_1 + 0x51) = 0;
  *(uint8_t *)(param_1 + 0x55) = 0;
  *(uint8_t *)(param_1 + 0x56) = 0;
  *(uint8_t *)(param_1 + 0x5a) = 0;
  return;
}

/* @k10d resubmit_cpucom_context @ 0x10434642
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 121_menu_item_state (unit names are model-proposed)
 * @end */

__attribute__((noinline)) void resubmit_cpucom_context(int param_1)

{
  cpucom_ctx_resubmit((CpucomStatusCtx *)(uintptr_t)(*(uint32_t *)(param_1 + 0x1c)),(char *)(param_1 + 4));
  return;
}

/* @k10d update_status_flags_from_params @ 0x1043465a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 121_menu_item_state (unit names are model-proposed)
 * purpose:
 *   Maps input parameters to status codes and writes them to a state object via a setter
 *   function.
 * summary:
 *   The function reads values from param_2 using helper functions at 0x10435546 and
 *   0x10435554, mapping them to specific indices (0-4) and boolean flags. It then calls
 *   cpucom_status_ctx_set_field multiple times with the pointer at param_1+0x1c to set various
 *   status fields (indices 0, 1, 3, 4, 5, 0xe, 0x14). It also queries param_1 via
 *   read_byte_at_offset_0x14, read_byte_at_offset_0x15, and read_byte_at_offset_0x16 to set
 *   boolean status bits. Finally, if param_3 is non-zero, it calls resubmit_cpucom_context.
 * @end */

void update_status_flags_from_params(int param_1,void *param_2,int param_3)

{
  uint8_t uVar1;
  uint8_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar6;
  
  uVar2 = 0;
  iVar3 = FUN_10435546((uint32_t *)(param_2));
  uVar1 = 1;
  if (iVar3 == 0) {
    iVar3 = 4;
    uVar2 = 1;
  }
  else if (iVar3 == 1) {
    iVar3 = 3;
  }
  else if (iVar3 == 2) {
    iVar3 = 2;
    uVar1 = 0;
  }
  else if ((iVar3 == 3) || (iVar3 == 4)) {
    iVar3 = 1;
  }
  else {
    iVar3 = 0;
  }
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(0),(uint)(iVar3));
  iVar4 = FUN_10435546((uint32_t *)((int)param_2 + 0x14));
  if (iVar4 == 0) {
    iVar4 = FUN_10435554((int)param_2 + 0x14);
    iVar5 = 2;
    if (iVar4 == 0) {
      iVar5 = 1;
    }
    if ((iVar5 == 2) && (iVar3 == 1)) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  else if (iVar4 == 1) {
    iVar5 = 4;
  }
  else if (iVar4 == 2) {
    iVar5 = 3;
  }
  else {
    iVar5 = 0;
  }
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(1),(uint)(iVar5));
  uVar6 = *(uint32_t *)(param_1 + 0x1c);
  iVar3 = read_byte_at_offset_0x14(param_1);
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(uVar6)), (int)(3),(uint)(iVar3 != 0));
  uVar6 = *(uint32_t *)(param_1 + 0x1c);
  iVar3 = read_byte_at_offset_0x15(param_1);
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(uVar6)), (int)(4),(uint)(iVar3 != 0));
  uVar6 = *(uint32_t *)(param_1 + 0x1c);
  iVar3 = read_byte_at_offset_0x16(param_1);
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(uVar6)), (int)(5),(uint)(iVar3 != 0));
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(0xe),(uint)(uVar1));
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (int)(0x14),(uint)(uVar2));
  if (param_3 != 0) {
    resubmit_cpucom_context(param_1);
  }
  return;
}

/* @k10d set_flag_and_conditional_call @ 0x104347b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 121_menu_item_state (unit names are model-proposed)
 * purpose:
 *   Writes a boolean to an object field and conditionally invokes a helper on the object.
 * summary:
 *   The function calls cpucom_status_ctx_set_field with the value at param_1+0x1c, the constant
 *   2, and a boolean derived from param_2. If param_3 is non-zero, it then calls
 *   resubmit_cpucom_context with param_1. The specific roles of the callees and the object
 *   structure are unknown.
 * @end */

void set_flag_and_conditional_call(int param_1,int param_2,int param_3)

{
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 2,param_2 != 0);
  if (param_3 != 0) {
    resubmit_cpucom_context(param_1);
  }
  return;
}

/* @k10d get_standby_timeout_ms @ 0x104347e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 121_menu_item_state (unit names are model-proposed)
 * purpose:
 *   Returns the standby timeout duration in milliseconds based on the current setting
 *   value.
 * summary:
 *   The function first checks a condition via camera_settings_store_is_dirty and refreshes
 *   the settings working copy if true. It then reads setting ID 0x9b using setting_get and
 *   maps the value to a specific timeout duration: 60s, 180s, 300s, 600s, or 1800s
 *   (converted to milliseconds), or 0 if disabled/unknown. This behavior is consistent with
 *   a camera power-saving or standby timer configuration.
 * @end */

uint32_t get_standby_timeout_ms(int param_1)

{
  bool bVar2;
  uint32_t uVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x9b);
  switch(uVar1) {
  case 0:
    uVar1 = 60000;
    break;
  case 1:
    uVar1 = 180000;
    break;
  case 2:
    uVar1 = 300000;
    break;
  case 3:
    uVar1 = 600000;
    break;
  case 4:
    uVar1 = 1800000;
    break;
  case 5:
  default:
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d scan_key_table_and_report @ 0x10434858
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 121_menu_item_state (unit names are model-proposed)
 * purpose:
 *   Iterates through two virtual method tables to find a matching key ID, or constructs a
 *   default event object if none is found.
 * summary:
 *   The function takes a pointer to a virtual object (param_2) and scans two arrays of
 *   32-bit IDs (DAT_1059f2cc and DAT_1059f328) by calling virtual slots 2 and 5
 *   respectively. If a call returns non-zero, it returns 1. If no match is found in either
 *   table (or param_2 is null), it instantiates a temporary object of class cls_105a6eac,
 *   passes it to cpucom_status_get_pkt_at along with a value from
 *   param_1, and calls virtual slot 3 of the temporary object with argument 3. The prior
 *   note suggesting this is a key-scan is consistent with the pattern of iterating ID
 *   tables.
 * @end */

int scan_key_table_and_report(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  cls_105a6eac cStack_10;
  
  iVar3 = 0;
  if (param_2 != (int *)0x0) {
    iVar2 = 0;
    do {
      iVar1 = (((vtbl_entry*)(*param_2))[2].fn)
                        ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,
                         *(uint32_t *)(DAT_1059f2cc/*ROM*/ + iVar2));
      if (iVar1 != 0) {
        iVar3 = 1;
        break;
      }
      iVar2 = iVar2 + 4;
    } while (iVar2 < 0x5c);
    if (iVar3 != 0) {
      return iVar3;
    }
    iVar2 = 0;
    do {
      iVar3 = (((vtbl_entry*)(*param_2))[6].fn)
                        ((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,
                         *(uint32_t *)(DAT_1059f328/*ROM*/ + iVar2));
      if (iVar3 != 0) {
        iVar3 = 1;
        break;
      }
      iVar2 = iVar2 + 4;
      iVar3 = 0;
    } while (iVar2 < 0x8c);
  }
  if (iVar3 == 0) {
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x30)),&cStack_10);
    iVar3 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 3);
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  }
  return iVar3;
}

/* @k10d reset_settings_subblocks @ 0x10434912
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed, then calls three reset functions for two
 *   parameter sets.
 * summary:
 *   The function takes an object pointer, dereferences the pointer at offset 0xc to get a
 *   settings object. It calls camera_settings_store_is_dirty to check a condition; if true,
 *   it calls settings_refresh_working_copy to update the working copy. It then calls
 *   camera_settings_store_set_slot_field_a, camera_settings_store_set_slot_field_b, and
 *   camera_settings_store_set_slot_field_c twice, each time with the settings object and parameters
 *   (0,0) followed by (0,1). This pattern suggests resetting or initializing two distinct
 *   sub-blocks or channels of the settings.
 * @end */

void reset_settings_subblocks(int param_1)

{
  bool bVar1;
  
  bVar1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,0);
  camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,0);
  camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,0);
  camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,1);
  camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,1);
  camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,1);
  return;
}

/* @k10d update_settings_status_flags @ 0x1043499a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * @end */

void update_settings_status_flags(int param_1,int param_2)

{
  struct {
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_14;
  bool bVar3;
  int iVar1;
  int iVar2;
  uint32_t uVar4;
  int *piVar5;
  uint32_t auStack_2c[1];
  piVar5 = (int *)auStack_2c;
  media_drive_mgr_dispatch_cmd2((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),(uint)(*(int *)(param_1 + 0x40) == 1),2);
  if (param_2 == 0) {
    bVar3 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
    if (bVar3) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
    }
    _cfg_14.uStack_14 = 0;
    _cfg_14.uStack_10 = 0;
    _cfg_14.uStack_c = 0;
    *piVar5 = (int)&_cfg_14.uStack_c;
    iVar1 = media_drive_mgr_get_slot_info((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),0,&_cfg_14.uStack_14,&_cfg_14.uStack_10,(uint32_t *)*piVar5);
    camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_14,0);
    camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_10,0);
    camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_c,0);
    *piVar5 = (int)&_cfg_14.uStack_c;
    iVar2 = media_drive_mgr_get_slot_info((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),1,&_cfg_14.uStack_14,&_cfg_14.uStack_10,(uint32_t *)*piVar5);
    camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_14,1);
    camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_10,1);
    camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_c,1);
    if (iVar1 == 0) {
      if (iVar2 == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = 2;
      }
    }
    else if (iVar2 == 0) {
      uVar4 = 1;
    }
    else {
      uVar4 = 3;
    }
  }
  else {
    uVar4 = 0;
  }
  iVar1 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
  top_lcd_ctrl_set_icon_pair((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),uVar4);
  return;
}

/* @k10d compute_exposure_value_from_settings @ 0x10434abe
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads exposure-related settings, computes a clamped value, and writes it to a control
 *   register.
 * summary:
 *   Refreshes the settings working copy if needed. Selects a set of setting IDs based on
 *   param_2 (0x12 vs other), likely corresponding to different exposure modes or metering
 *   states. Calls call_helper_and_notify_result with these values to compute a result,
 *   clamps it to 9999, and writes the lower 16 bits to an object obtained from
 *   get_or_init_singleton_104aa272 via write_two_words_to_channel.
 * @end */

uint32_t compute_exposure_value_from_settings(int param_1,int param_2)

{
  bool bVar4;
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar5;
  uint uVar6;
  uint8_t uVar7;
  uint8_t uVar8;
  uint8_t *puVar9;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_30[12];
    uint8_t pad_0_[16];
    uint32_t uStack_14;
    int iStack_10;
    uint8_t pad_1_[3];
    uint8_t uStack_9;
  } frame_;
  puVar9 = frame_.auStack_30;
  bVar4 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar4) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  if (param_2 == 0x12) {
    frame_.iStack_10 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x161);
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x164);
    frame_.uStack_14 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x163);
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x162);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc2);
    iVar5 = 0x16b;
    uVar8 = (char)uVar2;
    uVar7 = (char)uVar3;
  }
  else {
    frame_.iStack_10 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x51);
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x54);
    frame_.uStack_14 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x53);
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x52);
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xc2);
    iVar5 = 0x5b;
    uVar8 = (char)uVar2;
    uVar7 = (char)uVar3;
  }
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar5);
  puVar9[3] = uVar8;
  puVar9[7] = uVar7;
  puVar9[0xb] = (char)uVar2;
  uVar6 = call_helper_and_notify_result(&frame_.uStack_9,frame_.iStack_10,iVar1,frame_.uStack_14,puVar9[3],puVar9[7],puVar9[0xb]);
  if (9999 < uVar6) {
    uVar6 = 9999;
  }
  iVar1 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
  top_lcd_ctrl_set_numeric_pair((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),0,uVar6 & 0xffff);
  return 1;
}

/* @k10d check_field_at_offset_0x1c @ 0x10434bf8
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit field at offset 0x1c of the object and returns whether a helper reports
 *   it equals 1.
 * summary:
 *   Dereferences param_1 + 0x1c and passes it with constant 0xe to
 *   cpucom_status_ctx_get_field. The function returns true only when that callee returns 1.
 *   No camera-specific behavior is evident from the pseudocode or the single unnamed
 *   callee.
 * @end */

bool check_field_at_offset_0x1c(int param_1)

{
  int iVar1;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 0xe);
  return iVar1 == 1;
}

/* @k10d dispatch_event_by_type_10434c16 @ 0x10434c16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_event_by_type_10434c16(uint32_t param_1,void *param_2,uint param_3)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = _DAT_105bb638/*ROM*/ & param_3;
  if (uVar3 == _DAT_105bb59c/*ROM*/) {
    if ((param_3 == _DAT_105bb5a0/*ROM*/) || (uVar3 == _DAT_105bb5b4/*ROM*/)) {
      iVar2 = 1;
    }
    else if (uVar3 == _DAT_105bb5a4/*ROM*/) {
      iVar2 = 2;
    }
    else if ((param_3 == _DAT_105bb5a8/*ROM*/) || (uVar3 == _DAT_105bb5b8/*ROM*/)) {
      iVar2 = 3;
    }
    else if ((param_3 == _DAT_105bb5ac/*ROM*/) || (uVar3 == _DAT_105bb5bc/*ROM*/)) {
      iVar2 = 4;
    }
    else {
      iVar2 = 5;
      if (param_3 != _DAT_105bb5b0/*ROM*/) {
        iVar2 = 1;
      }
    }
    uVar1 = init_and_set_value_10434d94(param_1,param_2,iVar2);
  }
  else if (uVar3 == _DAT_105bb5d0/*ROM*/) {
    write_field_at_offset_four_1043554e((int)param_2,param_3);
    uVar1 = mso_init_and_set_value_10434ee8(param_1,param_2,0);
  }
  else if (uVar3 == _DAT_105bb5f0/*ROM*/) {
    write_field_at_offset_four_1043554e((int)param_2,param_3);
    uVar1 = mso_send_message_with_optional_payload(param_1,param_2,0);
  }
  else if (uVar3 == _DAT_105bb60c/*ROM*/) {
    mso_write_param_to_buffer(param_1,param_2,1);
    if (uVar3 == _DAT_105bb618/*ROM*/) {
      write_field_at_offset_four_1043554e((int)param_2 + 0x14,param_3);
      uVar1 = initialize_object_field_with_value(param_1,param_2,0);
    }
    else {
      write_field_at_offset_four_1043554e((int)param_2 + 0x14,param_3);
      uVar1 = dispatch_mode_change_request_10435152(param_1,param_2,0);
    }
  }
  else if (uVar3 == _DAT_105bb624/*ROM*/) {
    if (param_3 == _DAT_105bb62c/*ROM*/) {
      *(uint8_t *)((int)param_2 + 0x2c) = 1;
      *(uint32_t *)((int)param_2 + 0x30) = 4;
    }
    else if (param_3 == _DAT_105bb630/*ROM*/) {
      *(uint8_t *)((int)param_2 + 0x2c) = 1;
      *(uint32_t *)((int)param_2 + 0x30) = 1;
    }
    write_field_at_offset_four_1043554e((int)param_2,param_3);
    uVar1 = mso_write_param_to_buffer(param_1,param_2,0);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d init_and_set_value_10434d94 @ 0x10434d94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a target object and conditionally sets a computed value on it.
 * summary:
 *   Calls store_value_to_pointer_1043554a to initialize param_2 with 0. If param_3 is non-
 *   zero, it calls mso_select_value_by_two_indices with param_1 and param_3, then passes the
 *   result to write_field_at_offset_four_1043554e along with param_2. Always returns 1.
 * @end */

__attribute__((noinline)) uint32_t init_and_set_value_10434d94(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a(param_2,0);
  if (param_3 != 0) {
    uVar1 = mso_select_value_by_two_indices(param_1,param_3);
    write_field_at_offset_four_1043554e((int)param_2,uVar1);
  }
  return 1;
}


/* @k10d read_byte_at_offset_0x14 @ 0x10433ce8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the byte located at offset 0x14 from the pointer passed in param_1.
 * summary:
 *   The function performs a single memory read from the address (param_1 + 0x14) and
 *   returns the resulting byte. It has no callees and no side effects. The specific meaning
 *   of the data at this offset is not determinable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint8_t read_byte_at_offset_0x14(int param_1)

{
  return *(uint8_t *)(param_1 + 0x14);
}
