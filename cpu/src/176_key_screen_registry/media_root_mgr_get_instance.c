/* @k10d media_root_mgr_get_instance @ 0x10482f6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t media_root_mgr_get_instance(void)
{
  /* Singleton guard: if the camera object has not yet been created,
   * set the flag, construct it in place, and link it into the registry list. */
  if (_DAT_8004886c == 0) {
    _DAT_8004886c = 1;
    media_root_mgr_new((cls_105ab7d8 *)0x80048858);
    prepend_to_singly_linked_list((void *)0x80010054);
  }
  return 0x80048858;
}
