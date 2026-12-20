/* @k10d dcf_ext_registry_get_instance @ 0x1047dd7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dcf_ext_registry_get_instance(void)

{
  if (iRam80048830 == 0) {
    iRam80048830 = 1;
    dcf_ext_registry_new((void *)0x80048814/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010000/*SDRAM*/);
  }
  return 0x80048814/*SDRAM*/;
}
