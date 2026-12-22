/* @k10d get_or_init_sram_object_103c40b8 @ 0x103c40b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 056_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103c40b8(void)

{
  if (iRam8001be6c == 0) {
    iRam8001be6c = 1;
    cls_10595294_new((cls_10595294 *)0x8001be48/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f600/*SDRAM*/);
  }
  return (void *)0x8001be48/*SDRAM*/;
}
