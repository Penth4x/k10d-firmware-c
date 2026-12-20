/* @k10d tiff_byte_order_util_get_instance @ 0x1049c57c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t tiff_byte_order_util_get_instance(void)

{
  /* Lazy-init: on first call, allocate the SRAM buffer node and link it
     into the free-list; subsequent calls skip straight to the return. */
  if (_DAT_8004900c/*SDRAM*/ == 0) {
    _DAT_8004900c/*SDRAM*/ = 1;
    tiff_byte_order_util_new(0x80049008/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80010574/*SDRAM*/);
  }
  return 0x80049008/*SDRAM*/;
}
