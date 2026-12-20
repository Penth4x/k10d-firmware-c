/* @k10d rtc_clock_mgr_get_instance @ 0x1046d20c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 155_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Lazy singleton: on first call, mark the created-flag, construct the
   settings object, and prepend it to the global object list. */
uint32_t rtc_clock_mgr_get_instance(void)

{
  if (_DAT_80048774/*SDRAM*/ == 0) {
    _DAT_80048774/*SDRAM*/ = 1;
    rtc_clock_mgr_new((cls_105a9000 *)0x8004876c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fec8/*SDRAM*/);
  }
  return 0x8004876c/*SDRAM*/;
}
