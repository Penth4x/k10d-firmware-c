/* @k10d gui_item_set_listener @ 0x10494608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_item_set_visible 0x10494596)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_set_listener(int raw_self, uint32_t listener)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  self->listener = (void *)listener;
}
