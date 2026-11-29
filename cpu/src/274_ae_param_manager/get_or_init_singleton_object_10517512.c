/* @k10d get_or_init_singleton_object_10517512 @ 0x10517512
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_singleton_object_10517512(void)
{
  // Lazy-init: on first call, set the ready flag, construct the object,
  // and register its list node; always return the object address.
  if (_DAT_8005a150/*SDRAM*/ == 0) {
    _DAT_8005a150/*SDRAM*/ = 1;
    cls_105d6524_new((cls_105d6524 *)0x8005a148/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80013380/*SDRAM*/);
  }
  return 0x8005a148/*SDRAM*/;
}
