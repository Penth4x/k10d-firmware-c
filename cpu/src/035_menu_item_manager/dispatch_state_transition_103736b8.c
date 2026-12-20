/* @k10d dispatch_state_transition_103736b8 @ 0x103736b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_state_transition_103736b8(cls_105584bc *menu_mgr)

{
  char state_byte;
  uint32_t *subobj_ptr;

  subobj_ptr = &menu_mgr->field_0x464;

  state_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)subobj_ptr);
  if (state_byte != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)subobj_ptr, 1);
  }

  switch ((uintptr_t)menu_mgr->field_0x24) {
  case 0x0:
    invoke_virtual_slot_twenty_twice((int)subobj_ptr);
    process_param_subobject((int)menu_mgr);
    break;
  case 0x1:
    break;
  case 0x2:
    process_param_subobject((int)menu_mgr);
    break;
  case 0x3:
    goto code_r0x10373716;
  case 0x4:
    goto code_r0x10373726;
  case 0x5:
    process_param_subobject((int)menu_mgr);
    goto code_r0x10373716;
  case 0x6:
    process_param_subobject((int)menu_mgr);
    goto code_r0x10373726;
  case 0x7:
    goto code_r0x10373736;
  case 0x8:
    process_param_subobject((int)menu_mgr);
    goto code_r0x10373736;
  case 0x9:
    goto code_r0x10373746;
  case 0xa:
    goto code_r0x10373756;
  case 0xb:
    process_param_subobject((int)menu_mgr);
    goto code_r0x10373746;
  case 0xc:
    process_param_subobject((int)menu_mgr);
    goto code_r0x10373756;
  case 0xd:
    register_menu_item_and_set_flag_1038fab6((int)subobj_ptr);
  default:
    goto LAB_1037376c;
  }
  register_eight_menu_items_1038f7e6((int)subobj_ptr);
LAB_1037376c:
  state_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)subobj_ptr);
  if (state_byte != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)subobj_ptr, 0);
  }
  return;
code_r0x10373756:
  invoke_virtual_slot_two_sequence_1038ffae((int)subobj_ptr);
  goto LAB_1037376c;
code_r0x10373746:
  invoke_virtual_slot_two_sequence_1038fe7e((int)subobj_ptr);
  goto LAB_1037376c;
code_r0x10373736:
  register_eight_menu_items_1038fd4e((int)subobj_ptr);
  goto LAB_1037376c;
code_r0x10373726:
  register_menu_items_with_flags((int)subobj_ptr);
  goto LAB_1037376c;
code_r0x10373716:
  register_eight_menu_items_1038faee((int)subobj_ptr);
  goto LAB_1037376c;
}
