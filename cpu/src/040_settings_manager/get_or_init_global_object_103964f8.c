/* @k10d get_or_init_global_object_103964f8 @ 0x103964f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 040_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_global_object_103964f8(void)

{
  if (_DAT_8001a6c4/*SDRAM*/ == 0) {
    _DAT_8001a6c4/*SDRAM*/ = 1;
    cls_10562eec_new((cls_10562eec *)0x8001a640/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000464c/*SDRAM*/);
  }
  return 0x8001a640/*SDRAM*/;
}
