/* @k10d run_exposure_sequence_10367ff4 @ 0x10367ff4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 010_capture_menu_init (unit names are model-proposed)
 * purpose:
 *   Executes a timed exposure cycle, polling for completion and handling timeout or error
 *   states.
 * summary:
 *   Initializes the object state and starts a sequence via
 *   init_struct_and_call_handler_1036bfc0. It enters a polling loop using
 *   register_and_activate_event, waiting for a status code (0xb) to trigger progress
 *   updates via register_menu_item_with_limit. Upon exit, it performs cleanup, delays, and
 *   selects a final state string based on the result code stored at offset 0xa8.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_exposure_sequence_10367ff4(cls_105579a8 *mode_mgr)

{
  uint16_t field_a0;
  uint8_t field_a2;
  uint32_t setting_val;
  uint32_t status_code;
  int poll_result;

  write_second_field_of_struct(mode_mgr, 0);
  set_flag_and_dispatch_event(mode_mgr, 1);
  field_a0 = *(uint16_t *)((int)mode_mgr + 0xa0);
  field_a2 = *(uint8_t *)((int)mode_mgr + 0xa2);
  setting_val = get_setting_0xa3_with_refresh((int *)0x800158d4 /*SDRAM*/);
  init_struct_and_call_handler_1036bfc0((void *)mode_mgr, field_a0, field_a2, (char)setting_val);
  mode_mgr->field_0xa8 = 0x2e;
  mode_mgr->field_0xa6 = 1;
  while (poll_result = register_and_activate_event((cls_105579a8 *)mode_mgr), poll_result == 0xb) {
    setting_val = get_sram_field_at_offset_0x3c((uint32_t)mode_mgr);
    register_menu_item_with_limit(0x80018060 /*SDRAM*/, setting_val);
  }
  mode_mgr->field_0xa6 = 0;
  if (poll_result == 1) {
    register_menu_item_with_limit(0x80018060 /*SDRAM*/, 100);
  }
  else if (poll_result != 2) {
    lookup_and_copy_result((void *)mode_mgr, (uint32_t *)(0x80015910 /*SDRAM*/));
    lookup_and_copy_result((void *)mode_mgr, (uint32_t *)(0x80015b24 /*SDRAM*/));
    lookup_and_copy_result((void *)mode_mgr, (uint32_t *)(0x80015d38 /*SDRAM*/));
    init_object_with_two_ids_10368174(mode_mgr, 0x10);
    check_kernel_call_success_10459fea(0x7d0);
    goto LAB_103680f8;
  }
  lookup_and_copy_result((void *)mode_mgr, (uint32_t *)(0x80015910 /*SDRAM*/));
  lookup_and_copy_result((void *)mode_mgr, (uint32_t *)(0x80015b24 /*SDRAM*/));
  lookup_and_copy_result((void *)mode_mgr, (uint32_t *)(0x80015d38 /*SDRAM*/));
LAB_103680f8:
  check_kernel_call_success_10459fea(0x3e8);
  set_flag_and_call_helper_10368282((void *)mode_mgr);
  write_second_field_of_struct(mode_mgr, 1);
  status_code = mode_mgr->field_0xa8;
  setting_val = _DAT_105bb5f4 /*ROM*/;
  if (status_code != 3) {
    if (status_code < 4) {
      if ((status_code != 0) && (status_code != 1)) {
        return;
      }
    }
    else if ((status_code != 7) && (status_code != 10)) {
      if (status_code != 0x29) {
        return;
      }
      if (DAT_800043a1 /*SDRAM*/ != '\0') {
        setting_val = _DAT_105bb5f8 /*ROM*/;
      }
    }
  }
  forward_param_to_global_offset(mode_mgr, setting_val);
  return;
}
