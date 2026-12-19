/* @k10d gui_component_get_pos @ 0x10493c24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_pos 0x10493c08)
 * purpose:
 *   Reached from the candidate only through 16 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_get_pos(int raw_out, uint32_t *raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  uint32_t *out = (uint32_t *)(void *)raw_out;
  uint32_t pos_pair[2];

  copy_two_words_to_buffer((int)pos_pair, (ushort *)self->drawable);
  out[1] = pos_pair[1];
  out[0] = pos_pair[0];
}
