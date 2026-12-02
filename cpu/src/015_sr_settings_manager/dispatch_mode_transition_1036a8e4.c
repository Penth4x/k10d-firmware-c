/* @k10d dispatch_mode_transition_1036a8e4 @ 0x1036a8e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 015_sr_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a state transition based on two integer parameters, calling specific
 *   handlers and returning a result from a final helper.
 * summary:
 *   The function branches on the first two integers in param_2. If the first is 4 or 5, it
 *   calls call_two_helpers_with_param_1036ac46. For specific second values (0xc-0x11, 0x18,
 *   0x19), it calls one of several handlers (test_low_two_bits_of_helper,
 *   test_bits_2_and_3_of_status, forward_param_to_global_offset) and sets a local variable
 *   to a specific integer (2, 8, 9, 10, or 0xb). It then calls
 *   get_or_create_singleton_object_1036c796 and passes its result along with the local
 *   integer to read_array_element_bounded, returning the result of that call. If no branch
 *   matches, it returns param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_10557ba8 * dispatch_mode_transition_1036a8e4(cls_10557ba8 *self, int *transition_pair)

{
  int sub_code;
  uint32_t singleton_id;
  cls_10557ba8 *result;
  uint32_t array_index;

  if ((*transition_pair == 4) || (*transition_pair == 5)) {
    call_two_helpers_with_param_1036ac46(self);
  }
  if (*transition_pair == 4) {
    sub_code = transition_pair[1];
    if (sub_code == 0xe) {
      sub_code = test_low_two_bits_of_helper(self);
      if (sub_code == 0) {
        return self;
      }
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 0xb;
    }
    else if (sub_code == 0xd) {
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 8;
    }
    else if (sub_code == 0x10) {
      sub_code = test_low_two_bits_of_helper(self);
      if (sub_code == 0) {
        return self;
      }
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 10;
    }
    else if (sub_code == 0xf) {
      sub_code = test_bits_2_and_3_of_status(self);
      if (sub_code == 0) {
        return self;
      }
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 9;
    }
    else {
      if ((((sub_code != 0x11) && (sub_code != 9)) && (sub_code != 0x18)) && (sub_code != 0x19)) {
        if (sub_code != 0xc) {
          return self;
        }
        forward_param_to_global_offset(self, _DAT_105bb5ac/*ROM*/);
        return self;
      }
      singleton_id = get_or_create_singleton_object_1036c796();
      array_index = 2;
    }
  }
  else {
    if (*transition_pair != 6) {
      return self;
    }
    singleton_id = get_or_create_singleton_object_1036c796();
    array_index = 2;
  }
  result = (cls_10557ba8 *)read_array_element_bounded((uint32_t *)singleton_id, array_index);
  return result;
}
