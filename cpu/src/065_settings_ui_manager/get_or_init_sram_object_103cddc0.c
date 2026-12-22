/* @k10d get_or_init_sram_object_103cddc0 @ 0x103cddc0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 065_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103cddc0(void)

{
  if (iRam8001c004 == 0) {
    iRam8001c004 = 1;
    cls_10595c20_new((cls_10595c20 *)0x8001bfe0/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f6c8/*SDRAM*/);
  }
  return (void *)0x8001bfe0/*SDRAM*/;
}
