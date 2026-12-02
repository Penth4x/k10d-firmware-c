/* @k10d dispatch_mode_transition_event_1036772a @ 0x1036772a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int dispatch_mode_transition_event_1036772a(cls_105579a8 *mode_mgr,int *event_ids)

{
  int event_id;
  uint32_t singleton_ptr;
  cls_105579a8 *result_obj;
  uint32_t array_index;

  if ((*event_ids == 4) || (*event_ids == 5)) {
    call_two_helpers_with_timeout_10367b84(mode_mgr);
  }
  if (*event_ids != 4) {
    if (*event_ids != 6) {
      return (int)mode_mgr;
    }
    goto LAB_10367832;
  }
  if (*(int *)&mode_mgr->field_0x14 != 0) {
    if (*(int *)&mode_mgr->field_0x14 != 3) {
      return (int)mode_mgr;
    }
    if (event_ids[1] != 0x11) {
      return (int)mode_mgr;
    }
    goto LAB_10367832;
  }
  result_obj = mode_mgr;
  if (mode_mgr->field_0x9c == 0) {
    event_id = event_ids[1];
    if (event_id == 0xc) {
      singleton_ptr = get_or_create_singleton_object_1036c796();
      array_index = 0xd;
LAB_103677dc:
      result_obj = (cls_105579a8 *)read_array_element_bounded((uint32_t *)singleton_ptr,array_index);
    }
    else if (event_id == 0x18) {
      mode_mgr->field_0x9c = 1;
      call_virtual_slot_8_after_init(mode_mgr);
    }
    else if (event_id == 0x11) {
      dispatch_mode_transition_10367f40(mode_mgr);
      singleton_ptr = get_or_create_singleton_object_1036c796();
      array_index = 2;
      goto LAB_103677dc;
    }
  }
  else if (mode_mgr->field_0x9c == 1) {
    event_id = event_ids[1];
    if (event_id != 0xc) {
      if (event_id == 0x18) {
        singleton_ptr = get_or_create_singleton_object_1036c796();
        array_index = 0xd;
      }
      else {
        if (event_id != 0x11) goto LAB_103677e8;
        run_exposure_sequence_10367ff4(mode_mgr);
        singleton_ptr = get_or_create_singleton_object_1036c796();
        array_index = 2;
      }
      goto LAB_103677dc;
    }
    mode_mgr->field_0x9c = 0;
    call_virtual_slot_8_after_init(mode_mgr);
  }
LAB_103677e8:
  event_id = event_ids[1];
  if ((event_id == 0x28) || (event_id == 0xe)) {
    adjust_and_notify_counter((void *)mode_mgr,0);
    return (int)result_obj;
  }
  if ((event_id == 0x27) || (event_id == 0xd)) {
    adjust_and_notify_counter((void *)mode_mgr,1);
    return (int)result_obj;
  }
  if ((event_id != 0x19) && (event_id != 9)) {
    return (int)result_obj;
  }
LAB_10367832:
  singleton_ptr = get_or_create_singleton_object_1036c796();
  event_id = read_array_element_bounded((uint32_t *)singleton_ptr,2);
  return event_id;
}
