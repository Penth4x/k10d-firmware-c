/* @k10d konami_s1_get_instance @ 0x10489718
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void * konami_s1_get_instance(void)

{
  if (iRam80048c34 == 0) {
    iRam80048c34 = 1;
    konami_s1_new((cls_105b3870 *)0x80048c1c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010398/*SDRAM*/);
  }
  return (void *)0x80048c1c/*SDRAM*/;
}
