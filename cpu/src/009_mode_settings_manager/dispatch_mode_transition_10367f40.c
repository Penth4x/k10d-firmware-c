/* @k10d dispatch_mode_transition_10367f40 @ 0x10367f40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_mode_transition_10367f40(cls_105579a8 *mode_mgr)

{
  uint16_t event_id;
  uint8_t event_type;
  uint32_t setting_val;
  int dispatch_result;

  set_flag_and_dispatch_event(mode_mgr, 0);
  event_id = *(uint16_t *)((int)mode_mgr + 0xa0);
  event_type = *(uint8_t *)((int)mode_mgr + 0xa2);
  setting_val = get_setting_0xa3_with_refresh((int *)0x800158d4);
  dispatch_result = dispatch_event_with_stack_param(mode_mgr, event_id, event_type, (char)setting_val);
  check_kernel_call_success_10459fea(0x3e8);
  if (dispatch_result == 1) {
    lookup_and_copy_result((void *)__frv_reg_unset(4), (uint32_t *)__frv_reg_unset(5));
    lookup_and_copy_result(mode_mgr, (uint32_t *)0x80015b24);
    lookup_and_copy_result(mode_mgr, (uint32_t *)0x80015d38);
  }
  else {
    lookup_and_copy_result(mode_mgr, (uint32_t *)0x80015910);
    lookup_and_copy_result(mode_mgr, (uint32_t *)0x80015b24);
    lookup_and_copy_result(mode_mgr, (uint32_t *)0x80015d38);
    init_object_with_two_ids_10368174(mode_mgr, 0x10);
    check_kernel_call_success_10459fea(0x7d0);
  }
  return;
}
