/* @k10d svc_menu_release_aging_loop @ 0x1046f9e4
 * name: verified (ROM-verified: service-menu release aging loop)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Runs release cycles for dust removal aging. Shows "RELEASE TIMES" progress when
 *   param_3 != 0. Loops param_2 times, or until stopped when param_2 < 1 (aging mode).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_menu_release_aging_loop(int param_1,uint8_t *param_2,int param_3,uint8_t *param_4)

{
  char osd_buf[80];
  int singleton;
  uint32_t dispatcher;
  void *rel_ctx;
  cls_105a6eac cfg;
  int cycle = 0;
  bool finite = (0 < (int)param_2);

  singleton = get_or_create_singleton_object_104bb22a();
  dispatcher = *(uint32_t *)(singleton + 4);
  rel_ctx = svc_obj_get_release_ctx(param_1);
  svc_obj_set_cancel_flag(param_1, 0);
  forward_event_to_subobject(param_1,1);
  release_context_two_fields(rel_ctx);
  release_three_sub_objects((uint32_t)rel_ctx);
  configure_object_subsystem(param_1,0);
  cls_105a6eac_new(&cfg);

  /* Wait for initial state */
  if (svc_obj_get_cancel_flag(param_1) == '\0') {
    do {
      copy_four_bytes_from_struct_field_1045e59a(svc_obj_get_eeprom_cfg_ptr(param_1),&cfg);
      if (test_field_bit_or_nonzero(&cfg,4) != 0) break;
      check_kernel_call_success_10459fea(0xa);
    } while (svc_obj_get_cancel_flag(param_1) == '\0');
  }

  /* Show "RELEASE TIMES" header if requested */
  if (param_3 != 0) {
    sr_dma_command(param_1,2,5,(byte *)(0x105a95d8/*ROM*/),7,0xff);
  }

  /* Main release cycle loop */
  do {
    if (svc_obj_get_cancel_flag(param_1) != '\0') break;
    cycle++;

    /* Show progress: "n" or "n / m" */
    if (param_3 != 0) {
      osd_buf[0] = '\0';
      if (finite) {
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a95ec/*ROM: "%4d / %4d"*/,(void *)(uintptr_t)cycle,param_2);
      } else {
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a95e8/*ROM: "%4d"*/,(void *)(uintptr_t)cycle,param_2);
      }
      sr_dma_command(param_1,4,7,(byte *)osd_buf,7,0xff);
    }

    /* Release cycle */
    release_three_sub_objects((uint32_t)rel_ctx);
    if (finite) {
      dispatch_mode_transition_104b7cd0((int)(dispatcher),(char *)svc_obj_get_listener_cb(param_1),0);
    }

    /* Wait for transaction completion */
    while (check_transaction_context_flag((int)rel_ctx) != 0 &&
           svc_obj_get_cancel_flag(param_1) == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    release_struct_fields_10466d06(rel_ctx);

    while (check_transaction_context_valid((int)rel_ctx) != 0 &&
           svc_obj_get_cancel_flag(param_1) == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    release_context_two_fields(rel_ctx);

    while (check_transaction_context_flag((int)rel_ctx) != 0 &&
           svc_obj_get_cancel_flag(param_1) == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    release_struct_fields_10466d06(rel_ctx);

    while (check_transaction_context_valid((int)rel_ctx) != 0 &&
           svc_obj_get_cancel_flag(param_1) == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    release_context_two_fields(rel_ctx);
    release_struct_fields_10466d8a(rel_ctx);
    check_kernel_call_success_10459fea(0x64);

  } while (!finite || cycle < (int)param_2);

  /* Teardown */
  configure_object_subsystem(param_1,1);
  release_struct_fields_10466d8a(rel_ctx);
  release_context_two_fields(rel_ctx);
  forward_event_to_subobject(param_1,0);

  /* Show "END" if requested */
  if (param_3 != 0) {
    sr_dma_command(param_1,6,8,(byte *)(0x105a95f8/*ROM: "END"*/),2,0xff);
  }

  svc_obj_set_cancel_flag(param_1, 0);
  forward_event_to_subobject(param_1,0);
  cls_105a6eac_delete(&cfg,2);
}
