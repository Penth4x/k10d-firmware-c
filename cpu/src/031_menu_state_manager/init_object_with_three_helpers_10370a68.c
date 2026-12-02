/* @k10d init_object_with_three_helpers_10370a68 @ 0x10370a68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by zeroing a field and calling three helper functions on it.
 * summary:
 *   The function takes a pointer to an object, sets the 4-byte field at offset 0x14 to
 *   zero, then calls call_helper_on_struct_field_1036c46c with no arguments. It
 *   subsequently calls compute_and_send_two_channel_offsets with a pointer to the field at
 *   offset 0x18, and finally calls call_helper_on_struct_field_1036c41a with the object
 *   pointer, the offset 0x18 pointer, and the integer 1. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as an initialization sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_object_with_three_helpers_10370a68(cls_1055a164 *obj)

{
  cls_1055a164 *sub_obj;
  // zero the 4-byte word at offset 0x14 (within struct padding region 0xc–0x23)
  *(uint32_t *)((int)obj + 0x14) = 0;
  call_helper_on_struct_field_1036c46c();
  sub_obj = (cls_1055a164 *)((int)obj + 0x18);
  compute_and_send_two_channel_offsets(sub_obj);
  call_helper_on_struct_field_1036c41a(obj, sub_obj, 1);
  return;
}
