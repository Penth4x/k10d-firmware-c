/* @k10d get_or_init_sram_object_103cd7a4 @ 0x103cd7a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 065_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103cd7a4(void)

{
  if (iRam8001bfdc == 0) {
    iRam8001bfdc = 1;
    cls_10595b8c_new((cls_10595b8c *)0x8001bfb8/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f6b4/*SDRAM*/);
  }
  return (void *)0x8001bfb8/*SDRAM*/;
}
