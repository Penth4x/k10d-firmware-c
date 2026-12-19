/* @k10d gui_factory_get_instance @ 0x10495746
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a static buffer, initializing it once on first call.
 * summary:
 *   Checks the flag at 0x80048fb0; if zero, sets it to 1 and calls two unnamed initializers
 *   (gui_factory_new and prepend_to_singly_linked_list) with fixed SDRAM
 *   addresses. Always returns the address 0x80048f94. The pattern is a lazy one-time
 *   initialization of a shared data structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t gui_factory_get_instance(void)

{
  /* Lazy one-time init: set flag, allocate 28-byte object, prepend to linked list */
  if (_DAT_80048fb0/*SDRAM*/ == 0) {
    _DAT_80048fb0/*SDRAM*/ = 1;
    gui_factory_new((uint32_t *)0x80048f94/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80010508/*SDRAM*/);
  }
  return 0x80048f94/*SDRAM*/;
}
