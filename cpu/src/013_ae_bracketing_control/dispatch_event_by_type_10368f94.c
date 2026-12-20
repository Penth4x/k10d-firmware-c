/* @k10d dispatch_event_by_type_10368f94 @ 0x10368f94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_10557b38 * dispatch_event_by_type_10368f94(cls_10557b38 *obj, int *event)

{
  int event_code;
  uint32_t singleton_ptr;
  cls_10557b38 *result;

  if ((obj->field_0x2b5 != '\0') || (obj->field_0x2b6 != '\0') ||
      (obj->field_0x2b7 != '\0') || (obj->field_0x2b8 != '\0')) {
    obj->field_0x2b5 = 0;
    obj->field_0x2b6 = 0;
    obj->field_0x2b7 = 0;
    obj->field_0x2b8 = 0;
    ((vtbl_entry *)(obj->field_0x0))[8].fn(
        (int)&obj->field_0x0 + (int)((vtbl_entry *)(obj->field_0x0))[8].adj);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  }

  if (*event != 4) {
    return obj;
  }

  event_code = event[1];

  if (event_code == 0x27) {
    if (obj->field_0x2a8 == '\0') {
      return obj;
    }
    check_and_dispatch_virtual_call(obj, event[2] & 0xff);
    return obj;
  }

  if (event_code == 0x28) {
    if (obj->field_0x2a8 == '\0') goto LAB_1036911e;
    event_code = check_and_invoke_virtual_slot(obj, event[2] & 0xff);
  }
  else {
    if (event_code == 6) {
      if (obj->field_0x2a8 == '\0') {
        return obj;
      }
      poll_until_flag_clear_10369650(obj, event[2] & 0xff);
      return obj;
    }
    if (event_code != 0x12) {
      if (event_code == 0x25) {
        init_object_with_sram_pointers(obj);
        return obj;
      }
      if (event_code == 0x26) {
        initialize_object_with_params_10369510(obj);
        return obj;
      }
      if (event_code == 9) {
        invoke_virtual_slot_8_after_init(obj);
        return obj;
      }
      if (event_code == 0x10) {
        poll_and_process_event_flag_10369804(obj);
        return obj;
      }
      if (event_code == 0xf) {
        poll_and_process_event_flag_1036988e(obj);
        return obj;
      }
      if (event_code == 0xe) {
        poll_and_process_pending_event(obj);
        return obj;
      }
      if (event_code == 0xd) {
        poll_and_process_event_loop(obj);
        return obj;
      }
      if ((event_code != 0x18) && (event_code != 0x19) && (event_code != 0x11)) {
        if (event_code != 0xc) {
          return obj;
        }
        forward_param_to_global_offset(obj, _DAT_105bb5ac /* ROM */);
        return obj;
      }
      goto LAB_1036911e;
    }
    if (obj->field_0x2a8 == '\0') goto LAB_1036911e;
    event_code = poll_until_flag_clears(obj, event[2] & 0xff);
  }

  if (event_code != 0) {
    return obj;
  }

LAB_1036911e:
  dispatch_state_based_on_flag_103694bc(obj);
  singleton_ptr = get_or_create_singleton_object_1036c796();
  result = (cls_10557b38 *)read_array_element_bounded((uint32_t *)singleton_ptr, 2);
  return result;
}
