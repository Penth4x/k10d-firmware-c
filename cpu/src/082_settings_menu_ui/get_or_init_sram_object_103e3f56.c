/* @k10d get_or_init_sram_object_103e3f56 @ 0x103e3f56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 082_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103e3f56(void)

{
  if (iRam8001c550 == 0) {
    iRam8001c550 = 1;
    cls_10596f7c_new((cls_10596f7c *)0x8001c500/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((uint32_t *)(0x8000f948/*SDRAM*/));
  }
  return (void *)0x8001c500/*SDRAM*/;
}
