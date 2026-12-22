/* @k10d get_or_create_singleton_object_103e979c @ 0x103e979c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 084_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_create_singleton_object_103e979c(void)

{
  if (iRam8001c6f0 == 0) {
    iRam8001c6f0 = 1;
    cls_105977ac_new((cls_105977ac *)0x8001c6cc/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fa10/*SDRAM*/);
  }
  return (void *)0x8001c6cc/*SDRAM*/;
}
