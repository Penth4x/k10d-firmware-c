/* @k10d dcf_host_handler_mgr_get_instance @ 0x1047d00a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dcf_host_handler_mgr_get_instance(void)

{
  if (iRam80048800 == 0) {
    iRam80048800 = 1;
    dcf_host_handler_mgr_new((cls_105aabd0 *)0x800487f8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffd8/*SDRAM*/);
  }
  return 0x800487f8/*SDRAM*/;
}
