/* @k10d init_struct_with_two_zero_fields @ 0x10370a2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_struct_with_two_zero_fields(cls_1055a164 *obj)

{
  // offsets 0x14 and 0x68 fall inside the unnamed pad/tail regions of cls_1055a164
  *(uint32_t *)((int)obj + 0x68) = 0;
  *(uint32_t *)((int)obj + 0x14) = 0;
  call_helper_on_struct_field_1036c46c();
  compute_and_send_two_channel_offsets((cls_1055a164 *)((int)obj + 0x18));
  call_helper_on_struct_field_1036c41a(obj, (cls_1055a164 *)((int)obj + 0x18), 1);
  return;
}
