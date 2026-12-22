/* @k10d get_or_init_sram_object_103e78de @ 0x103e78de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 083_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103e78de(void)

{
  if (iRam8001c640 == 0) {
    iRam8001c640 = 1;
    cls_1059733c_new((cls_1059733c *)0x8001c61c/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f9c0/*SDRAM*/);
  }
  return (void *)0x8001c61c/*SDRAM*/;
}
