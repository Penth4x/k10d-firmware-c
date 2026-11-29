/* @k10d get_or_create_singleton_object_104fb12e @ 0x104fb12e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t get_or_create_singleton_object_104fb12e(void)
{
  if (_DAT_8005a08c == 0) {
    _DAT_8005a08c = 1;
    cls_105d436c_new((cls_105d436c *)0x8005a00c);
    prepend_to_singly_linked_list((void *)0x80010cc4);
  }
  return 0x8005a00c;
}
