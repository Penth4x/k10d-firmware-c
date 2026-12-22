/* @k10d get_or_create_singleton_object_103e6480 @ 0x103e6480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 083_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_create_singleton_object_103e6480(void)

{
  if (iRam8001c5f0 == 0) {
    iRam8001c5f0 = 1;
    cls_10597214_new((cls_10597214 *)0x8001c5cc/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f998/*SDRAM*/);
  }
  return (void *)0x8001c5cc/*SDRAM*/;
}
