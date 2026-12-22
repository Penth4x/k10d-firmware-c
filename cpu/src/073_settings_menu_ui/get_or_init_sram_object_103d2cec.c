/* @k10d get_or_init_sram_object_103d2cec @ 0x103d2cec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 073_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103d2cec(void)

{
  if (iRam8001c16c == 0) {
    iRam8001c16c = 1;
    cls_10596154_new((cls_10596154 *)0x8001c148/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f77c/*SDRAM*/);
  }
  return (void *)0x8001c148/*SDRAM*/;
}
