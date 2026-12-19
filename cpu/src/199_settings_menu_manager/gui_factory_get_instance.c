/* @k10d gui_factory_get_instance @ 0x10495746
 * name: verified (structural evidence: lazy one-time init at 0x80048fb0; returns 0x80048f94)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns the singleton GuiComponentFactory pointer, initializing it once on first call.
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
