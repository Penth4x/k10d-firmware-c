/* @k10d dispatch_state_machine_on_magic @ 0x10366b50
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a magic value at offset 0x50 and dispatches to different handler branches based
 *   on state codes.
 * summary:
 *   The function validates a 4-byte identifier at param_1+0x50 against 0x3060031. If
 *   matched, it calls write_second_field_of_struct, gathers several fields from the object,
 *   and enters a loop calling init_object_and_notify while register_and_activate_event
 *   returns 10. It then sleeps for 1000 units and branches on the final return value of
 *   register_and_activate_event (5, 4, or 1) to call different handlers. If the magic does
 *   not match or specific conditions are met, it calls forward_param_to_global_offset or
 *   read_array_element_bounded with values from get_or_create_singleton_object_1036c796.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int dispatch_state_machine_on_magic(void *mode_obj)

{
  int event_code;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x68;
  uint32_t *handler_args;
  uint8_t handler_args_buf[12];

  handler_args = (uint32_t *)handler_args_buf;
  if (*(int *)((int)mode_obj + 0x50) == 0x3060031) {
    write_second_field_of_struct(mode_obj, 0);
    field_0x5c = *(uint32_t *)((int)mode_obj + 0x5c);
    field_0x60 = *(uint32_t *)((int)mode_obj + 0x60);
    field_0x68 = *(uint32_t *)((int)mode_obj + 0x68);
    handler_args[0] = *(uint32_t *)((int)mode_obj + 0x64);
    handler_args[1] = field_0x68;
    /* byte slot at offset 0xb: must use opaque pointer form to preserve ldub+stb pair */
    *(uint8_t *)((int)handler_args + 0xb) = DAT_800043a0;
    init_struct_and_call_handler_1036c1fe((void *)mode_obj, (int)mode_obj + 0x6c, field_0x5c,
        field_0x60, handler_args[0], handler_args[1],
        *(uint8_t *)((int)handler_args + 0xb));
    while (event_code = register_and_activate_event((cls_105579a8 *)mode_obj), event_code == 10) {
      init_object_and_notify(mode_obj);
    }
    check_kernel_call_success_10459fea(0x3e8);
    write_second_field_of_struct(mode_obj, 1);
    if (event_code == 5) {
      init_object_with_sram_ref_10367096(mode_obj, 8);
      return (int)mode_obj;
    }
    if (event_code == 4) {
      init_object_with_sram_ref_10367096(mode_obj, 9);
      return (int)mode_obj;
    }
    if (event_code == 1) {
      event_code = read_field_at_offset_100((void *)mode_obj);
      if (event_code == 0xb) goto LAB_10366c3c;
      field_0x5c = get_or_create_singleton_object_1036c796();
      field_0x60 = 0xd;
    }
    else {
      uRam800043a4 = 5;
      field_0x5c = get_or_create_singleton_object_1036c796();
      field_0x60 = 1;
    }
  }
  else {
    event_code = read_field_at_offset_100((void *)mode_obj);
    if (event_code == 0xb) {
LAB_10366c3c:
      forward_param_to_global_offset(mode_obj, _DAT_105bb5ac);
      return (int)mode_obj;
    }
    field_0x5c = get_or_create_singleton_object_1036c796();
    field_0x60 = 0xd;
  }
  event_code = read_array_element_bounded((uint32_t *)field_0x5c, field_0x60);
  return event_code;
}
