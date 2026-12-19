/* @k10d gui_factory_new @ 0x1049679a
 * name: verified (structural evidence: heap_alloc(0x1c); stores vtable; calls get_or_init_singleton_10491684)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and initializes a GuiComponentFactory (28 bytes): sets up the OSD context
 *   singleton and registers 46 sprite leaf components in pairs.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

/* WARNING: Instruction at (ram,0x104967b6) overlaps instruction at (ram,0x104967b4)
    */

uint32_t * gui_factory_new(uint32_t *raw_self)
{
  uint32_t helper_ret;
  int loop_count;
  int entry_idx;

  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)0x1c), raw_self != (uint32_t *)0x0)) {
    GuiComponentFactory *self = (GuiComponentFactory *)(void *)raw_self;
    cls_105a5c2c_new((cls_105a5c2c *)(void *)&self->info_tables, 0);
    helper_ret = get_or_init_singleton_10491684();
    self->osd_ctx = helper_ret;
    entry_idx = 0;
    loop_count = 0x2e;
    do {
      helper_ret = gui_factory_build_sprite_leaf(raw_self, entry_idx * _DAT_1056b224 * 4 + -0x7fffb944, 0, 0);
      send_param_to_80048f7c(helper_ret);
      helper_ret = gui_factory_build_sprite_leaf(raw_self, (entry_idx + 1) * _DAT_1056b224 * 4 + -0x7fffb944, 0, 0);
      send_param_to_80048f7c(helper_ret);
      loop_count = loop_count + -1;
      entry_idx = entry_idx + 2;
    } while (-1 < loop_count);
  }
  return raw_self;
}
