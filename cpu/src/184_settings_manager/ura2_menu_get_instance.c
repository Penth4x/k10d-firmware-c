/* @k10d ura2_menu_get_instance @ 0x10488998
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t ura2_menu_get_instance(void)

{
  if (_DAT_80048bbc/*SDRAM*/ == 0) {
    _DAT_80048bbc/*SDRAM*/ = 1;
    ura2_menu_new((cls_105b34ec *)0x80048b6c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010360/*SDRAM*/);
  }
  return 0x80048b6c/*SDRAM*/;
}
