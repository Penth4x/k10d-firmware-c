/* @k10d get_or_init_singleton_104aa272 @ 0x104aa272
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Lazy-initialise the settings-manager singleton: on first call, set the
   ready-flag at 0x800490a0, construct the object at 0x80049094, and link
   the list head at 0x80010600.  Always returns the object address. */
uint32_t top_lcd_subsystem_get_instance(void)

{
  if (_DAT_800490a0/*SDRAM*/ == 0) {
    _DAT_800490a0/*SDRAM*/ = 1;
    top_lcd_subsystem_new((cls_105b6e2c *)0x80049094/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010600/*SDRAM*/);
  }
  return 0x80049094/*SDRAM*/;
}
