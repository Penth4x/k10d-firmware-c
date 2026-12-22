/* @k10d get_or_init_ram_object_103d3918 @ 0x103d3918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 073_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_ram_object_103d3918(void)

{
  if (iRam8001c1bc == 0) {
    iRam8001c1bc = 1;
    cls_10596278_new((cls_10596278 *)0x8001c198/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f7a4/*SDRAM*/);
  }
  return (void *)0x8001c198/*SDRAM*/;
}
