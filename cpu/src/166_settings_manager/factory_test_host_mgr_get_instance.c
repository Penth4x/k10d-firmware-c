/* @k10d factory_test_host_mgr_get_instance @ 0x1047316c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t factory_test_host_mgr_get_instance(void)

{
  /* One-shot init guard: 0 = not yet constructed, 1 = ready */
  if (_DAT_8004878c/*SDRAM*/ == 0) {
    _DAT_8004878c/*SDRAM*/ = 1;
    factory_test_host_mgr_new((cls_105aa2f4 *)0x80048784/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fef0/*SDRAM*/);
  }
  return 0x80048784/*SDRAM*/;
}
