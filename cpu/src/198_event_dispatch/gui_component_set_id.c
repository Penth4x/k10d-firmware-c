/* @k10d gui_component_set_id @ 0x10493da0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the memory location at offset 4 of the first argument.
 * summary:
 *   The function performs a single 32-bit store to *(param_1 + 4) using param_2. It has no
 *   callees and no other side effects. The specific role of the data structure pointed to
 *   by param_1 is not determinable from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_set_id(uint32_t *raw_self, uint32_t value)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  self->component_id = value;
}
