/* @k10d get_or_init_sram_object_103c0f94 @ 0x103c0f94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void * get_or_init_sram_object_103c0f94(void)

{
  if (_DAT_8001bdf4/*SDRAM*/ == 0) {
    _DAT_8001bdf4/*SDRAM*/ = 1;
    cls_105950ac_new((cls_105950ac *)0x8001bdd0/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f5c4/*SDRAM*/);
  }
  return (void *)0x8001bdd0/*SDRAM*/;
}
