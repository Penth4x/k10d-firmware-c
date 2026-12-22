/* @k10d get_or_init_sram_object_103d0b28 @ 0x103d0b28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 067_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void * get_or_init_sram_object_103d0b28(void)

{
  if (_DAT_8001c0cc/*SDRAM*/ == 0) {
    _DAT_8001c0cc/*SDRAM*/ = 1;
    cls_10595f08_new((cls_10595f08 *)0x8001c0a8/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f72c/*SDRAM*/);
  }
  return (void *)0x8001c0a8/*SDRAM*/;
}
