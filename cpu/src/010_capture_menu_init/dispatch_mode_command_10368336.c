/* @k10d dispatch_mode_command_10368336 @ 0x10368336
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 010_capture_menu_init (unit names are model-proposed)
 * purpose:
 *   Dispatches a command code from param_2 to a handler or state setter on the object.
 * summary:
 *   Calls update_index_from_lookup on the object, then switches on param_2[1] to invoke
 *   dispatch_mode_change_event_10368890 with various integer arguments or set a flag at
 *   offset 0x15. If a handler returns 0, it calls get_or_create_singleton_object_1036c796
 *   and read_array_element_bounded. Finally, if the flag at offset 0x15 is set, it calls
 *   forward_param_to_global_offset with a global pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_10557a18 * dispatch_mode_command_10368336(cls_10557a18 *obj, int *cmd)

{
  uint32_t cmd_code;
  uint32_t singleton_ptr;
  cls_10557a18 *result;
  uint32_t array_index;

  update_index_from_lookup((void *)obj);
  cmd_code = (uint32_t)*cmd;
  result = obj;

  if (cmd_code == 1 || cmd_code == 2 || cmd_code != 4)
    goto epilogue;

  switch (cmd[1])
  {
  case 0xc:
    obj->field_0x15 = 1;
    goto epilogue;

  case 0xd:
    cmd_code = dispatch_mode_change_event_10368890(obj, 3);
    break;

  case 0xe:
    cmd_code = dispatch_mode_change_event_10368890(obj, 2);
    break;

  case 0xf:
    cmd_code = dispatch_mode_change_event_10368890(obj, 1);
    break;

  case 0x10:
    cmd_code = dispatch_mode_change_event_10368890(obj, 0);
    break;

  case 0x11:
    singleton_ptr = get_or_create_singleton_object_1036c796();
    array_index = 3;
    goto fetch_array_element;

  case 0x25:
    cmd_code = dispatch_mode_change_event_10368890(obj, 5);
    break;

  case 0x26:
    cmd_code = dispatch_mode_change_event_10368890(obj, 4);
    break;

  case 0x27:
    singleton_ptr = get_or_create_singleton_object_1036c796();
    array_index = 3;
    goto fetch_array_element;

  default:
    goto epilogue;
  }

  if (cmd_code == 0)
  {
    singleton_ptr = get_or_create_singleton_object_1036c796();
    array_index = 1;
fetch_array_element:
    result = (cls_10557a18 *)read_array_element_bounded((uint32_t *)singleton_ptr, array_index);
  }

epilogue:
  if (obj->field_0x15 != 0)
    forward_param_to_global_offset(obj, _DAT_105bb5ac /* ROM */);

  return result;
}
