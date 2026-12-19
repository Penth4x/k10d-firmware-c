/* @k10d gui_item_is_focusable @ 0x104945f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_item_set_visible 0x10494596)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

bool gui_item_is_focusable(int raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  return (self->focusable & self->active_state & self->base.visible) != 0;
}
