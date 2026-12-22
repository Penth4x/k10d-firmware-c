/* @k10d get_or_create_singleton_object_103df3d0 @ 0x103df3d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 081_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_create_singleton_object_103df3d0(void)

{
  if (iRam8001c3e0 == 0) {
    iRam8001c3e0 = 1;
    cls_10596ac4_new((cls_10596ac4 *)0x8001c3bc/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f8a8/*SDRAM*/);
  }
  return (void *)0x8001c3bc/*SDRAM*/;
}
