/* @k10d get_or_create_singleton_object_103ebe9e @ 0x103ebe9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 085_sr_settings_menu (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void * get_or_create_singleton_object_103ebe9e(void)

{
  if (_DAT_8001c790/*SDRAM*/ == 0) {
    _DAT_8001c790/*SDRAM*/ = 1;
    cls_10597b5c_new((cls_10597b5c *)0x8001c76c/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fa60/*SDRAM*/);
  }
  return (void *)0x8001c76c/*SDRAM*/;
}
