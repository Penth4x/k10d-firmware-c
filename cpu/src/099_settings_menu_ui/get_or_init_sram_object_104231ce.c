/* @k10d get_or_init_sram_object_104231ce @ 0x104231ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_init_sram_object_104231ce(void)

{
  if (iRam8001d168 == 0) {
    iRam8001d168 = 1;
    cls_1059dd24_new((cls_1059dd24 *)0x8001d108/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fbc8/*SDRAM*/);
  }
  return (void *)0x8001d108/*SDRAM*/;
}
