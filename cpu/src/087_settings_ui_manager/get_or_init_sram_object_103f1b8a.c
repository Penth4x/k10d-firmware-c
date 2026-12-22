/* @k10d get_or_init_sram_object_103f1b8a @ 0x103f1b8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 087_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103f1b8a(void)

{
  if (iRam8001c7b8 == 0) {
    iRam8001c7b8 = 1;
    cls_10597bf0_new((cls_10597bf0 *)0x8001c794/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fa74/*SDRAM*/);
  }
  return (void *)0x8001c794/*SDRAM*/;
}
