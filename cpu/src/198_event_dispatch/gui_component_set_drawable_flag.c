/* @k10d gui_component_set_drawable_flag @ 0x10493bf8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Passes the first argument's dereferenced value and the second argument to
 *   set_byte_at_offset_0x19.
 * summary:
 *   A one-line wrapper that dereferences param_1 and forwards both values to
 *   set_byte_at_offset_0x19. No local state is modified and no return value is used. The
 *   role of set_byte_at_offset_0x19 is unknown, so the subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_set_drawable_flag(int *raw_self, uint8_t flag)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  set_byte_at_offset_0x19((uint32_t)(uintptr_t)self->drawable, flag);
}
