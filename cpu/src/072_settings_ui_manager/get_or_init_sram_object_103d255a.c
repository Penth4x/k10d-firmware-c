/* @k10d get_or_init_sram_object_103d255a @ 0x103d255a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 072_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void * get_or_init_sram_object_103d255a(void)

{
  if (_DAT_8001c144/*SDRAM*/ == 0) {
    _DAT_8001c144/*SDRAM*/ = 1;
    cls_105960c0_new((cls_105960c0 *)0x8001c120/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f768/*SDRAM*/);
  }
  return (void *)0x8001c120/*SDRAM*/;
}
