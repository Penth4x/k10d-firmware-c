/* @k10d konami_fail_get_instance @ 0x104899a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void * konami_fail_get_instance(void)

{
  if (iRam80048c40 == 0) {
    iRam80048c40 = 1;
    konami_fail_new((cls_105b3890 *)0x80048c28/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103c8/*SDRAM*/);
  }
  return (void *)0x80048c28/*SDRAM*/;
}
