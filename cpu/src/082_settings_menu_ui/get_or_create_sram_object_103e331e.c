/* @k10d get_or_create_sram_object_103e331e @ 0x103e331e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 082_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_create_sram_object_103e331e(void)

{
  if (iRam8001c4d4 == 0) {
    iRam8001c4d4 = 1;
    cls_10596e58_new((cls_10596e58 *)0x8001c4b0/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f920/*SDRAM*/);
  }
  return (void *)0x8001c4b0/*SDRAM*/;
}
