/* ---------------------------------------------------------------------------
 * gui_box.c — GuiBox widget class (vtable 0x105b4cbc, 0x10 bytes, 3 methods)
 *
 * Methods (in ROM address order):
 *   gui_box_set_fill_color @ 0x10494b88
 *   gui_box_new            @ 0x10494ba4
 *   gui_box_delete         @ 0x10494bda
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_yuv_bitmap.h"
#include "gui_leaf.h"
#include "gui_box.h"

/* @k10d gui_box_set_fill_color @ 0x10494b88
 * name: verified (sets box drawable fill color and marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Updates the fill color of the box drawable and marks the widget dirty.
 * @end */
void gui_box_set_fill_color(GuiBox *self, uint32_t color)
{
  gui_yuv_bitmap_set_desc((GuiYuvBitmap *)(uintptr_t)((uint32_t)(uintptr_t)self->drawable), color);
  self->dirty = 1;
}

/* @k10d gui_box_new @ 0x10494ba4
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4cbc)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiBox (0x10 bytes): heap-allocates when self is NULL,
 *   constructs GuiLeaf base, and installs GUI_VTABLE_BOX.
 * @end */
GuiBox *gui_box_new(GuiBox *self)
{
  if ((self != (GuiBox *)0) ||
      (self = (GuiBox *)heap_alloc((void *)0x10), self != (GuiBox *)0)) {
    gui_leaf_new(self);
    self->vtable = (const vtbl_entry *)GUI_VTABLE_BOX;
  }
  return self;
}

/* @k10d gui_box_delete @ 0x10494bda
 * name: verified (structural evidence: restores vtable 0x105b4cbc; calls gui_leaf_delete; frees on flags&1)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiBox: restores GUI_VTABLE_BOX, destroys GuiLeaf
 *   base, and frees storage when (flags & 1) is set.
 * @end */
void gui_box_delete(GuiBox *self, uint flags)
{
  if (self != (GuiBox *)0) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_BOX;
    gui_leaf_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
