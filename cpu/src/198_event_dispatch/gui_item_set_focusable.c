/* @k10d gui_item_set_focusable @ 0x1049417c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_focus_container_on_exit 0x104940b4)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_set_focusable(int raw_self, uint8_t val)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  self->focusable = val;
  self->base.dirty = 1;
}
