/* @k10d gui_component_get_id @ 0x10493da6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * purpose:
 *   Reached from the candidate only through 19 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_component_get_id(int raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  return self->component_id;
}
