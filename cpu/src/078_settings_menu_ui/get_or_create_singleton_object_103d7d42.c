/* @k10d get_or_create_singleton_object_103d7d42 @ 0x103d7d42
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 078_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

void * get_or_create_singleton_object_103d7d42(void)

{
  if (iRam8001c29c == 0) {
    iRam8001c29c = 1;
    cls_1059656c_new((cls_1059656c *)0x8001c274/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000f808/*SDRAM*/);
  }
  return (void *)0x8001c274/*SDRAM*/;
}
