/* @k10d gui_component_get_drawable @ 0x10493dac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * purpose:
 *   Reached from the candidate only through 14 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_component_get_drawable(uint32_t *raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  return (uint32_t)(uintptr_t)self->drawable;
}
