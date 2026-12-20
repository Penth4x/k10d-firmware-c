/* @k10d konami_s2_get_instance @ 0x104897f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void * konami_s2_get_instance(void)

{
  if (iRam80048c38 == 0) {
    iRam80048c38 = 1;
    konami_s2_new((cls_105b38b0 *)0x80048c20/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103a8/*SDRAM*/);
  }
  return (void *)0x80048c20/*SDRAM*/;
}
