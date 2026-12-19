/* @k10d gui_component_match_id @ 0x10493dc4
 * name: ghidra (decompiled d327 to close a missing-decompile leak: it was called via a hardcoded
 *   (*(code *)&gui_component_match_id)() literal in gui_container_find_by_id / dispatch_virtual_if_flag_clear,
 *   which jumped back into ORIGINAL code. Now recompiled + referenced by symbol.)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Returns param_1 if its field at +4 equals param_2, else 0 (a match-by-field-4 predicate used by
 *   the event-dispatch virtual-method iterator).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_component_match_id(int raw_self, int id)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  if (self->component_id != (uint32_t)id) {
    return 0;
  }
  return raw_self;
}
