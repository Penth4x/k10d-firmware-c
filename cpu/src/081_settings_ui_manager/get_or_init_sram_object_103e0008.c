/* @k10d get_or_init_sram_object_103e0008 @ 0x103e0008
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 081_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103e0008(void)

{
  if (iRam8001c430 == 0) {
    iRam8001c430 = 1;
    cls_10596bf0_new((cls_10596bf0 *)0x8001c40c/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f8d0/*SDRAM*/);
  }
  return (void *)0x8001c40c/*SDRAM*/;
}
