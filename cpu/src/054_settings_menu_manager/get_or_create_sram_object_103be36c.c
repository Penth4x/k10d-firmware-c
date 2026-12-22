/* @k10d get_or_create_sram_object_103be36c @ 0x103be36c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_create_sram_object_103be36c(void)

{
  if (iRam8001bdcc == 0) {
    iRam8001bdcc = 1;
    cls_10594f8c_new((cls_10594f8c *)0x8001bd94/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((uint32_t *)(0x8000f5b0/*SDRAM*/));
  }
  return (void *)0x8001bd94/*SDRAM*/;
}
