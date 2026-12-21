/* ---------------------------------------------------------------------------
 * gui_focus_container.c — GuiFocusContainer widget class (vtable 0x105b47b4, 0x68 bytes, 5 methods)
 *
 * Methods (in ROM address order):
 *   gui_focus_container_new           @ 0x10493f72
 *   gui_focus_container_delete        @ 0x10493fa8
 *   gui_focus_container_on_enter      @ 0x10493fe0
 *   gui_focus_container_draw_children @ 0x10494018
 *   gui_focus_container_on_exit       @ 0x104940b4
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_container.h"
#include "gui_component.h"
#include "gui_focus_container.h"
#include "console_uart.h"

/* @k10d gui_focus_container_new @ 0x10493f72
 * name: verified (structural evidence: heap_alloc(0x68) when NULL; stores vtable 0x105b47b4; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of GuiFocusContainer (vtable 0x105b47b4, 0x68 bytes).
 * @end */
GuiFocusContainer *gui_focus_container_new(GuiFocusContainer *self)
{
  if (self != NULL || (self = (GuiFocusContainer *)heap_alloc((void *)0x68), self != NULL)) {
    gui_container_new(self);
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_FOCUS;
  }
  return self;
}

/* @k10d gui_focus_container_delete @ 0x10493fa8
 * name: verified (structural evidence: stores vtable 0x105b47b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of GuiFocusContainer (vtable 0x105b47b4).
 * @end */
void gui_focus_container_delete(GuiFocusContainer *self, uint flags)
{
  if (self != NULL) {
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_FOCUS;
    gui_container_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d gui_focus_container_on_enter @ 0x10493fe0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Finds the default focus child, invokes vt[7] on it, and notifies item focus gain.
 * @end */
void gui_focus_container_on_enter(GuiFocusContainer *self)
{
  GuiComponent **focused;

  focused = gui_container_find_default_focus(self);
  self->focused_item = focused;
  if (focused != NULL) {
    gui_comp_vcall0(*focused, 7);
    gui_item_on_focus_gain(&self->base);
  }
}

/* @k10d gui_focus_container_draw_children @ 0x10494018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Selects default focus, draws all visible unfocused children first (vt[8]),
 *   then draws the focused child last so focus highlights render on top.
 * @end */
void gui_focus_container_draw_children(GuiFocusContainer *self, uint32_t flags, void *arg3, void *arg4)
{
  GuiComponent **focused;
  GuiComponent **child_ptr;

  focused = gui_container_find_default_focus(self);
  self->focused_item = focused;
  if (focused == NULL || *focused == NULL) {
    console_printf((void *)0x105b48b4, (void *)focused, arg3, arg4);
  }

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    if (gui_component_is_visible(*child_ptr) != 0 && child_ptr != self->focused_item) {
      gui_comp_vcall0(*child_ptr, 8);
    }
    child_ptr++;
  }

  if (self->focused_item != NULL) {
    gui_comp_vcall0(*self->focused_item, 8);
  }
  gui_item_on_focus_blur(&self->base);
}

/* @k10d gui_focus_container_on_exit @ 0x104940b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Renders self, renders inactive children (vt[13]==0) via vt[10], then renders
 *   the focused child last via vt[10], and clears children dirty flags.
 * @end */
void gui_focus_container_on_exit(GuiFocusContainer *self)
{
  uint32_t sram_block;
  GuiComponent **child_ptr;

  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a01e(sram_block, self->base.base.component_id);

  if (gui_component_is_visible(&self->base.base) != 0) {
    gui_item_render(&self->base);

    child_ptr = (GuiComponent **)self->children.begin;
    while (child_ptr != (GuiComponent **)self->children.end) {
      if (gui_comp_vcall0_ret(*child_ptr, 13) == 0) {
        gui_comp_vcall0(*child_ptr, 10);
      }
      child_ptr++;
    }

    if (self->focused_item != NULL) {
      gui_comp_vcall0(*self->focused_item, 10);
    }
  }

  gui_container_set_children_dirty(self, 0);
  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a020(sram_block, self->base.base.component_id);
}
