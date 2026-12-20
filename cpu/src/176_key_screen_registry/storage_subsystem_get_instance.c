/* @k10d storage_subsystem_get_instance @ 0x104816ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t storage_subsystem_get_instance(void)

{
  if (iRam80048854 == 0) {
    iRam80048854 = 1;
    storage_subsystem_new((cls_105ab50c *)0x8004883c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010040/*SDRAM*/);
  }
  return 0x8004883c/*SDRAM*/;
}
