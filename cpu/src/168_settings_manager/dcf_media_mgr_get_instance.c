/* @k10d dcf_media_mgr_get_instance @ 0x1047c910
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dcf_media_mgr_get_instance(void)

{
  if (iRam800487f4 == 0) {
    iRam800487f4 = 1;
    dcf_media_mgr_new((cls_105aa9dc *)0x800487ec/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffc4/*SDRAM*/);
  }
  return 0x800487ec/*SDRAM*/;
}
