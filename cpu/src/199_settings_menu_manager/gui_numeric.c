/* ---------------------------------------------------------------------------
 * gui_numeric.c — GuiNumeric widget class (vtable 0x105b4ff0, 0x10 bytes)
 *
 * Methods:
 *   gui_numeric_set_format  @ 0x10495682
 *   gui_numeric_set_value   @ 0x1049569e
 *   gui_numeric_set_range   @ 0x104956ba
 *   gui_numeric_new         @ 0x104956d8
 *   gui_numeric_delete      @ 0x1049570e
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric_label.h"
#include "gui_leaf.h"
#include "gui_numeric.h"

/* @k10d gui_numeric_set_format @ 0x10495682
 * name: verified (delegates to numeric drawable format setter and marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Configures the numeric drawable's format flags and digit counts, then marks
 *   the widget dirty.
 * @end */
void gui_numeric_set_format(GuiNumeric *self, uint16_t *format_flags,
                            uint8_t min_digits, uint8_t max_digits)
{
  gui_numeric_label_set_value((GuiNumericLabel *)(uintptr_t)((int)self->drawable), format_flags, min_digits, max_digits);
  self->dirty = 1;
}

/* @k10d gui_numeric_set_value @ 0x1049569e
 * name: verified (delegates to numeric drawable value setter and marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Sets the numeric drawable's displayed value and marks the widget dirty.
 * @end */
void gui_numeric_set_value(GuiNumeric *self, uint16_t value)
{
  gui_numeric_label_set_color((GuiNumericLabel *)(uintptr_t)((int)self->drawable), value);
  self->dirty = 1;
}

/* @k10d gui_numeric_set_range @ 0x104956ba
 * name: verified (delegates to numeric drawable range setter and marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Sets the numeric drawable's min/max range and marks the widget dirty.
 * @end */
void gui_numeric_set_range(GuiNumeric *self, uint32_t min_value, uint16_t max_value)
{
  gui_numeric_label_set_h_layout((GuiNumericLabel *)(uintptr_t)((int)self->drawable), (uint16_t)min_value, max_value);
  self->dirty = 1;
}

/* @k10d gui_numeric_new @ 0x104956d8
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4ff0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiNumeric (0x10 bytes): heap-allocates when self is NULL,
 *   constructs GuiLeaf base, and installs GUI_VTABLE_NUMERIC.
 * @end */
GuiNumeric *gui_numeric_new(GuiNumeric *self)
{
  if ((self != (GuiNumeric *)0) ||
      (self = (GuiNumeric *)heap_alloc((void *)0x10), self != (GuiNumeric *)0)) {
    gui_leaf_new(self);
    self->vtable = (const vtbl_entry *)GUI_VTABLE_NUMERIC;
  }
  return self;
}

/* @k10d gui_numeric_delete @ 0x1049570e
 * name: verified (structural evidence: restores vtable 0x105b4ff0; calls gui_leaf_delete; frees on flags&1)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiNumeric: restores GUI_VTABLE_NUMERIC, destroys
 *   GuiLeaf base, and frees storage when (flags & 1) is set.
 * @end */
void gui_numeric_delete(GuiNumeric *self, uint flags)
{
  if (self != (GuiNumeric *)0) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_NUMERIC;
    gui_leaf_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
