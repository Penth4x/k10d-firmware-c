/* ---------------------------------------------------------------------------
 * gui_leaf.c — GuiLeaf widget class (vtable 0x105b49ec, 0x10 bytes, 11 methods)
 *
 * Methods (in ROM address order):
 *   gui_leaf_new                   @ 0x104946ea
 *   gui_leaf_delete                @ 0x10494720
 *   gui_leaf_noop_slot7            @ 0x10494758
 *   gui_leaf_mark_dirty_if_visible @ 0x1049475a
 *   gui_leaf_is_dirty              @ 0x10494778
 *   gui_leaf_render                @ 0x1049477e
 *   gui_leaf_set_visible           @ 0x104947b2
 *   gui_leaf_stub_false_a          @ 0x104947be
 *   gui_leaf_stub_false_b          @ 0x104947c2
 *   gui_leaf_noop_slot19           @ 0x104947c6
 *   gui_leaf_stub_false_c          @ 0x104947c8
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"

/* @k10d gui_leaf_new @ 0x104946ea
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b49ec)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiLeaf (0x10 bytes): heap-allocates when self is NULL,
 *   constructs GuiComponent base, and installs GUI_VTABLE_LEAF.
 * @end */
GuiLeaf *gui_leaf_new(GuiLeaf *self)
{
  if ((self != (GuiLeaf *)0) ||
      (self = (GuiLeaf *)heap_alloc((void *)0x10), self != (GuiLeaf *)0)) {
    gui_component_new((cls_105b45e4 *)(void *)self);
    self->vtable = (const vtbl_entry *)GUI_VTABLE_LEAF;
  }
  return self;
}

/* @k10d gui_leaf_delete @ 0x10494720
 * name: verified (structural evidence: restores vtable 0x105b49ec; calls gui_component_delete; frees on flags&1)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiLeaf: restores GUI_VTABLE_LEAF, destroys
 *   GuiComponent base, and frees storage when (flags & 1) is set.
 * @end */
void gui_leaf_delete(GuiLeaf *self, uint flags)
{
  if (self != (GuiLeaf *)0) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_LEAF;
    gui_component_delete((cls_105b45e4 *)(void *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_leaf_noop_slot7 @ 0x10494758
 * name: verified (bare ret returning r4 unchanged across 13 vtable slots)
 * unit: 199_settings_menu_manager
 * purpose:
 *   No-op virtual slot 7 preserving r4.
 * @end */
uint32_t gui_leaf_noop_slot7(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_leaf_mark_dirty_if_visible @ 0x1049475a
 * name: verified (marks leaf dirty if visible)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Sets self->dirty = 1 when the leaf is currently visible.
 * @end */
void gui_leaf_mark_dirty_if_visible(GuiLeaf *self)
{
  if (gui_component_is_visible((int)(uintptr_t)self) != 0) {
    self->dirty = 1;
  }
}

/* @k10d gui_leaf_is_dirty @ 0x10494778
 * name: verified (returns self->dirty byte)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns the dirty flag byte at offset 9.
 * @end */
uint8_t gui_leaf_is_dirty(GuiLeaf *self)
{
  return self->dirty;
}

/* @k10d gui_leaf_render @ 0x1049477e
 * name: verified (renders visible leaf via vt[28](this, 1) and clears dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   When visible, invokes vtable slot 28 with arg 1 to render the leaf, then
 *   clears self->dirty.
 * @end */
void gui_leaf_render(GuiLeaf *self)
{
  if (gui_component_is_visible((int)(uintptr_t)self) != 0) {
    gui_comp_vcall1(self, 28, 1);
  }
  self->dirty = 0;
}

/* @k10d gui_leaf_set_visible @ 0x104947b2
 * name: verified (sets self->visible and marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Updates leaf visibility and marks the widget dirty.
 * @end */
void gui_leaf_set_visible(GuiLeaf *self, uint8_t visible)
{
  self->visible = visible;
  self->dirty = 1;
}

/* @k10d gui_leaf_stub_false_a @ 0x104947be
 * name: verified (virtual stub returning 0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns 0 (non-focusable / false default virtual stub).
 * @end */
uint32_t gui_leaf_stub_false_a(void)
{
  return 0;
}

/* @k10d gui_leaf_stub_false_b @ 0x104947c2
 * name: verified (virtual stub returning 0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns 0 (false default virtual stub).
 * @end */
uint32_t gui_leaf_stub_false_b(void)
{
  return 0;
}

/* @k10d gui_leaf_noop_slot19 @ 0x104947c6
 * name: verified (bare ret returning r4 unchanged)
 * unit: 199_settings_menu_manager
 * purpose:
 *   No-op virtual slot 19 preserving r4.
 * @end */
uint32_t gui_leaf_noop_slot19(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_leaf_stub_false_c @ 0x104947c8
 * name: verified (virtual stub returning 0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns 0 (false default virtual stub).
 * @end */
uint32_t gui_leaf_stub_false_c(void)
{
  return 0;
}
