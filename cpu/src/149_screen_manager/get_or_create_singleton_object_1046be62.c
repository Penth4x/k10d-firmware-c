/* @k10d get_or_create_singleton_object_1046be62 @ 0x1046be62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 149_screen_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Singleton getter: on first call, initialises the cls_105a8c94 object at
 * 0x8004874C and prepends the node at 0x8000FEA0 to the module list;
 * subsequent calls return the cached object pointer immediately. */
uint32_t get_or_create_singleton_object_1046be62(void)

{
  if (_DAT_80048754/*SDRAM*/ == 0) {
    _DAT_80048754/*SDRAM*/ = 1;
    cls_105a8c94_new((cls_105a8c94 *)0x8004874c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fea0/*SDRAM*/);
  }
  return 0x8004874c/*SDRAM*/;
}
