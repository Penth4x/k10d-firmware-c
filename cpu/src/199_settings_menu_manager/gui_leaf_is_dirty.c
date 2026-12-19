/* @k10d gui_leaf_is_dirty @ 0x10494778
 * name: recovered by hand (uncatalogued leaf; stock: ldi:8 #9,r13 / ret:d / ldub @(r13,r4),r4)
 * unit: 199_settings_menu_manager (address-natural: between gui_leaf_mark_dirty_if_visible 0x1049475a
 *       and gui_leaf_render)
 * purpose:
 *   Returns the byte at offset 9 of the object (the flag gui_leaf_mark_dirty_if_visible sets and
 *   gui_leaf_render clears). Reached only through vtables: it was the
 *   most-called stock function left in the candidate's boot (854 of 1910 stock-code calls).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint8_t gui_leaf_is_dirty(int raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  return self->dirty;
}
