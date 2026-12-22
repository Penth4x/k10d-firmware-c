/* @k10d get_or_init_sram_object_103dac02 @ 0x103dac02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 079_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_103dac02(void)

{
  if (iRam8001c314 == 0) {
    iRam8001c314 = 1;
    cls_10596724_new((cls_10596724 *)0x8001c2f0/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f844/*SDRAM*/);
  }
  return (void *)0x8001c2f0/*SDRAM*/;
}
