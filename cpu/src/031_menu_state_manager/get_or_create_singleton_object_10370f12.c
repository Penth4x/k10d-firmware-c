/* @k10d get_or_create_singleton_object_10370f12 @ 0x10370f12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

uint32_t get_or_create_singleton_object_10370f12(void)

{
  if (_DAT_80018e94 == 0) {
    _DAT_80018e94 = 1;
    cls_10558104_new((cls_10558104 *)0x80018794);
    prepend_to_singly_linked_list((void *)0x80004494);
  }
  return 0x80018794;
}
