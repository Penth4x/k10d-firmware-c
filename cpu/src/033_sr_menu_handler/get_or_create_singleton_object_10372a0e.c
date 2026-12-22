/* @k10d get_or_create_singleton_object_10372a0e @ 0x10372a0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Lazy-init singleton: on first call, mark the flag, construct the object
   at 0x80018e98, and prepend its list node at 0x800044a8. */
uint32_t get_or_create_singleton_object_10372a0e(void)

{
  if (_DAT_80019328/*SDRAM*/ == 0) {
    _DAT_80019328/*SDRAM*/ = 1;
    cls_105584bc_new((cls_105584bc *)0x80018e98/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x800044a8/*SDRAM*/);
  }
  return 0x80018e98/*SDRAM*/;
}
