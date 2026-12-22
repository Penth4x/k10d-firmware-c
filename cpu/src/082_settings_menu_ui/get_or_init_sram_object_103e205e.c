/* @k10d get_or_init_sram_object_103e205e @ 0x103e205e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 082_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103e205e(void)

{
  if (iRam8001c4ac == 0) {
    iRam8001c4ac = 1;
    cls_10596dc4_new((cls_10596dc4 *)0x8001c484/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f90c/*SDRAM*/);
  }
  return (void *)0x8001c484/*SDRAM*/;
}
