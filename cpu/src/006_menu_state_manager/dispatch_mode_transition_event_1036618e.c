/* @k10d dispatch_mode_transition_event_1036618e @ 0x1036618e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 006_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "ae_register_writer_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_105577f8 * dispatch_mode_transition_event_1036618e(cls_105577f8 *mode_obj,int *event_code_ptr)

{
  int event_code;
  bool cycle_ok;
  char byte_0x27c;
  uint32_t singleton_ptr;
  cls_105577f8 *result;
  uint32_t array_index;

  if ((*event_code_ptr == 4) || (*event_code_ptr == 5)) {
    call_two_helpers_with_timeout_10366c68(mode_obj);
  }
  event_code = *event_code_ptr;
  result = mode_obj;
  if ((event_code == 1) || (event_code == 2)) goto LAB_1036652a;
  if (event_code != 4) {
    if (event_code != 5) {
      if (event_code != 6) goto LAB_1036652c;
      if (mode_obj->field_0x1c != 3) goto code_r0x1036651c;
    }
    goto LAB_1036652a;
  }
  event_code = mode_obj->field_0x1c;
  if (event_code != 0) {
    if (event_code == 1) {
      event_code = event_code_ptr[1];
      if (event_code == 0xc) {
        init_object_and_call_virtual_slot_10366ff0(mode_obj);
        goto LAB_1036652c;
      }
      if (event_code != 0x11) {
        if ((event_code != 9) && (event_code != 0x19)) {
          if (event_code != 0x18) goto LAB_1036652c;
          singleton_ptr = get_or_create_singleton_object_1036c796();
          array_index = 0xd;
          goto LAB_103664a4;
        }
        goto code_r0x1036651c;
      }
      result = (cls_105577f8 *)dispatch_state_machine_on_magic(mode_obj);
    }
    else if ((event_code == 3) && (event_code_ptr[1] == 0x11)) goto code_r0x1036651c;
    goto LAB_1036652a;
  }
  switch(event_code_ptr[1]) {
  case 9:
  case 0x19:
code_r0x1036651c:
    singleton_ptr = get_or_create_singleton_object_1036c796();
    array_index = 2;
    goto LAB_103664a4;
  case 10:
  case 0xb:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
    break;
  case 0xc:
    mode_obj->field_0x15 = 1;
    break;
  case 0xd:
    call_helper_on_struct_field_1036c4a8();
    event_code = poll_subsystem_state_change((cls_105b9458 *)mode_obj);
    if (event_code == 0) {
      if ((mode_obj->field_0x14 == '\0') &&
          (byte_0x27c = read_byte_at_offset_0x27c(mode_obj), byte_0x27c == '\0')) {
        init_object_with_sram_ref_10367096(mode_obj,0x12);
      }
    }
    else {
      mode_obj->field_0x4c = 0;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&mode_obj->field_0x20);
    }
    goto LAB_10366486;
  case 0xe:
    call_helper_on_struct_field_1036c4a8();
    event_code = poll_and_confirm_state_change((cls_105b9458 *)mode_obj);
    if (event_code == 0) {
      if ((mode_obj->field_0x14 == '\0') &&
          (byte_0x27c = read_byte_at_offset_0x27c(mode_obj), byte_0x27c == '\0')) {
        init_object_with_sram_ref_10367096(mode_obj,0x12);
      }
    }
    else {
      mode_obj->field_0x4c = 0;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&mode_obj->field_0x20);
    }
LAB_10366486:
    write_second_field_via_helper_1036c486(mode_obj,180000);
    goto LAB_1036652c;
  case 0xf:
    cycle_ok = cycle_state_value(mode_obj,0);
    if (cycle_ok) {
      dispatch_mode_state_update_10367558(mode_obj);
      mode_obj->field_0x4c = 3;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
LAB_103663a8:
      ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&mode_obj->field_0x20);
      goto LAB_1036652c;
    }
    break;
  case 0x10:
    cycle_ok = cycle_state_value(mode_obj,1);
    if (cycle_ok) {
      dispatch_mode_state_update_10367558(mode_obj);
      mode_obj->field_0x4c = 3;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      goto LAB_103663a8;
    }
    break;
  case 0x11:
    init_object_and_call_virtual_slot_1036701e(mode_obj);
    goto LAB_1036652c;
  case 0x18:
    singleton_ptr = get_or_create_singleton_object_1036c796();
    array_index = 0xd;
LAB_103664a4:
    result = (cls_105577f8 *)read_array_element_bounded((uint32_t *)singleton_ptr,array_index);
    break;
  case 0x25:
    event_code = cycle_mode_state_value(mode_obj,1);
    if (event_code != 0) {
      dispatch_mode_state_update_10367558(mode_obj);
      mode_obj->field_0x4c = 4;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      goto LAB_103663a8;
    }
    break;
  case 0x26:
    event_code = cycle_mode_state_value(mode_obj,0);
    if (event_code != 0) {
      dispatch_mode_state_update_10367558(mode_obj);
      mode_obj->field_0x4c = 4;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      goto LAB_103663a8;
    }
    break;
  case 0x27:
    event_code = adjust_exposure_parameter(mode_obj,1);
    if (event_code != 0) {
      dispatch_mode_state_update_10367558(mode_obj);
      mode_obj->field_0x4c = 4;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      goto LAB_103663a8;
    }
    break;
  case 0x28:
    event_code = adjust_exposure_parameter(mode_obj,0);
    if (event_code != 0) {
      dispatch_mode_state_update_10367558(mode_obj);
      mode_obj->field_0x4c = 4;
      (((vtbl_entry*)(mode_obj->field_0x0))[8].fn)
                ((int)&mode_obj->field_0x0 + (int)((vtbl_entry*)(mode_obj->field_0x0))[8].adj);
      goto LAB_103663a8;
    }
    break;
  default:
  }
LAB_1036652a:
LAB_1036652c:
  if (mode_obj->field_0x1c == 0) {
    if (mode_obj->field_0x15 != '\0') {
      event_code = read_field_at_offset_100((void *)(mode_obj));
      if (event_code == 0xb) {
        forward_param_to_global_offset(mode_obj,_DAT_105bb5ac/*ROM*/);
      }
      else {
        singleton_ptr = get_or_create_singleton_object_1036c796();
        result = (cls_105577f8 *)read_array_element_bounded((uint32_t *)singleton_ptr,0xd);
      }
    }
  }
  else {
    mode_obj->field_0x14 = 0;
    mode_obj->field_0x15 = 0;
  }
  return result;
}
