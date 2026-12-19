/* @k10d gui_component_is_dirty @ 0x10493dba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_dirty 0x10493db4)
 * purpose:
 *   Reached from the candidate only through 14 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint8_t gui_component_is_dirty(int raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  return self->dirty;
}
