/* @k10d gui_component_set_dirty @ 0x10493db4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * purpose:
 *   Reached from the candidate only through 13 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_set_dirty(int raw_self, uint8_t val)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  self->dirty = val;
}
