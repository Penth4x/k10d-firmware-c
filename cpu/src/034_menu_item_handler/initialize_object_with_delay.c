/* @k10d initialize_object_with_delay @ 0x1037335c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 034_menu_item_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void initialize_object_with_delay(cls_105584bc *obj)

{
  vtbl_entry *vtbl;

  call_helper_on_struct_field_1036c4a8();
  if (obj->field_0x1f != 0) {
    check_and_update_pair_fields_103739d4(obj);
  }
  obj->field_0x24 = 0xd;
  vtbl = (vtbl_entry *)obj->field_0x0;
  vtbl[8].fn((int)obj + (int)vtbl[8].adj);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x464);
  check_kernel_call_success_10459fea(0x3e8);
  invoke_slot2_on_two_offsets(obj);
  empty_stub_103736b6((uint32_t)obj);
  write_second_field_of_struct(obj, 1);
}
