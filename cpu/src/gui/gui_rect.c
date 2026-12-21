/* ---------------------------------------------------------------------------
 * gui_rect.c — GuiRect widget class (vtable 0x105b4bbc, 0x10 bytes, 6 methods)
 *
 * Methods (in ROM address order):
 *   gui_rect_set_color      @ 0x104949f6
 *   gui_rect_set_size       @ 0x10494a20
 *   gui_rect_set_bounds     @ 0x10494a7a
 *   gui_rect_new            @ 0x10494b04
 *   gui_rect_delete         @ 0x10494b3a
 *   gui_rect_clamp_min_size @ 0x10494b72
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_filled_rect.h"
#include "gui_leaf.h"
#include "gui_rect.h"

/* @k10d gui_rect_set_color @ 0x104949f6
 * name: verified (invokes drawable vt[5] color setter and marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Sets the rectangle drawable's color via drawable vtable slot 5 and marks
 *   the widget dirty.
 * @end */
void gui_rect_set_color(GuiRect *self, uint16_t color)
{
  const vtbl_entry *vt = gui_drawable_vtable(self->drawable);
  vt[5].fn((int)(uintptr_t)self->drawable + (int)vt[5].adj, color);
  self->dirty = 1;
}

/* @k10d gui_rect_set_size @ 0x10494a20
 * name: verified (clamps width/height via self vt[31], writes to drawable, marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Extracts width/height from size_words, clamps via self vtable slot 31,
 *   applies to self->drawable, and marks the widget dirty.
 * @end */
void gui_rect_set_size(GuiRect *self, uint32_t *size_words)
{
  const vtbl_entry *vt;
  uint16_t width;
  uint16_t height;

  width = (uint16_t)gui_size_get_width((const GuiSize *)(const void *)size_words);
  height = (uint16_t)gui_size_get_height((const GuiSize *)(const void *)size_words);
  vt = self->vtable;
  vt[31].fn((int)(uintptr_t)self + (int)vt[31].adj, &width, &height);
  gui_filled_rect_set_size((GuiFilledRect *)(uintptr_t)((uint32_t)(uintptr_t)self->drawable), width, height);
  self->dirty = 1;
}

/* @k10d gui_rect_set_bounds @ 0x10494a7a
 * name: verified (clamps size via vt[31], configures drawable via vt[4], sets pos via vt[2])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Clamps dimensions (vt[31]), updates drawable bounds (drawable vt[4]),
 *   repositions via self vt[2], and marks the widget dirty.
 * @end */
void gui_rect_set_bounds(GuiRect *self, uint32_t x, uint32_t y,
                         uint32_t w, uint16_t h, uint16_t extra)
{
  short adj_slot2;
  void *pair_ptr;
  uint32_t pair_buf[2];
  const vtbl_entry *vt;
  const vtbl_entry *draw_vt;

  vt = self->vtable;
  vt[31].fn((int)(uintptr_t)self + (int)vt[31].adj, &h, &extra);
  draw_vt = gui_drawable_vtable(self->drawable);
  draw_vt[4].fn((int)(uintptr_t)self->drawable + (int)draw_vt[4].adj, h, extra, x);
  adj_slot2 = *(const short *)((const char *)self->vtable + 0x10);
  pair_ptr = (void *)gui_point_new((GuiPoint *)(void *)pair_buf, y, w);
  vt = self->vtable;
  vt[2].fn((int)(uintptr_t)self + (int)adj_slot2, pair_ptr);
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  self->dirty = 1;
}

/* @k10d gui_rect_new @ 0x10494b04
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4bbc)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiRect (0x10 bytes): heap-allocates when self is NULL,
 *   constructs GuiLeaf base, and installs GUI_VTABLE_RECT.
 * @end */
GuiRect *gui_rect_new(GuiRect *self)
{
  if ((self != (GuiRect *)0) ||
      (self = (GuiRect *)heap_alloc((void *)0x10), self != (GuiRect *)0)) {
    gui_leaf_new(self);
    self->vtable = (const vtbl_entry *)GUI_VTABLE_RECT;
  }
  return self;
}

/* @k10d gui_rect_delete @ 0x10494b3a
 * name: verified (structural evidence: restores vtable 0x105b4bbc; calls gui_leaf_delete; frees on flags&1)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiRect: restores GUI_VTABLE_RECT, destroys GuiLeaf
 *   base, and frees storage when (flags & 1) is set.
 * @end */
void gui_rect_delete(GuiRect *self, uint flags)
{
  if (self != (GuiRect *)0) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_RECT;
    gui_leaf_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_rect_clamp_min_size @ 0x10494b72
 * name: verified (clamps width and height to minimum 2 pixels)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Enforces the 2x2 minimum bounding size for rectangular widgets.
 * @end */
void gui_rect_clamp_min_size(GuiRect *self, ushort *width, ushort *height)
{
  (void)self;
  if (*width < 2) {
    *width = 2;
  }
  if (*height < 2) {
    *height = 2;
  }
}
