/* @k10d send_two_config_packets_10472824 @ 0x10472824
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two configuration packets via factory_test_host_draw_text and updates a state
 *   object retrieved from service_ctrl_mgr_get_instance.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9f70 and DAT_105a9f80) and parameters. Between the calls, it retrieves a
 *   pointer from service_ctrl_mgr_get_instance, extracts a sub-pointer, and
 *   passes it to a series of state-update functions (deactivate_app_mode_context,
 *   invoke_virtual_method_one_arg, invoke_virtual_method_one, call_single_helper_1046d812).
 *   It also calls check_kernel_call_success_10459fea and
 *   wait_for_state_two_with_optional_delay. The specific subsystem is not identifiable from
 *   the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl_mgr.h"
#include "factory_test_host.h"
#include "service_ctrl.h"

void send_two_config_packets_10472824(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t *puVar3;
  uint16_t *puVar3_h;
  uint32_t auStackY_28[3];   /* grown: written through an alias up to +12 */
  
  puVar3 = (uint8_t *)auStackY_28;
  
  puVar3_h = (uint16_t *)auStackY_28;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9f70/*ROM*/,6,0xff,'\0');
  iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  uVar2 = *(uint32_t *)(iVar1 + 4);
  svc_usr_dat_clear_reset_all((ServiceCtrl *)(uintptr_t)(uVar2));
  check_kernel_call_success_10459fea(0x5);
  svc_set_debug_mode_flag((ServiceCtrl *)(uintptr_t)(uVar2),1);
  svc_set_cfdoor_open_flag((ServiceCtrl *)(uintptr_t)(uVar2),1);
  svc_settings_sync_all_entry((ServiceCtrl *)(uintptr_t)(uVar2));
  wait_for_state_two_with_optional_delay(param_1,1);
  puVar3_h[1] = 6;
  puVar3_h[3] = 0xff;
  puVar3[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9f80/*ROM*/,puVar3_h[1],puVar3_h[3],
               puVar3[0xb]);
  return;
}
