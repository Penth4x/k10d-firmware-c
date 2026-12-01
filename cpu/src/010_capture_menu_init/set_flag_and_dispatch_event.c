/* @k10d set_flag_and_dispatch_event @ 0x103681d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 010_capture_menu_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_flag_and_dispatch_event(cls_105579a8 *mode_mgr, int flag)

{
  int menu_item_id;
  
  mode_mgr->field_0x14 = 1;
  if (flag == 0) {
    menu_item_id = 0;
  }
  else {
    menu_item_id = 2;
  }
  register_and_select_menu_items_1038c638(0x80018060/*SDRAM*/, 0x15, menu_item_id, (uint)(flag != 0), 1);
  call_helper_on_struct_field_1036c46c();
  call_helper_on_struct_field_1036c41a(mode_mgr, (void *)0x80018060/*SDRAM*/, 1);
  return;
}
