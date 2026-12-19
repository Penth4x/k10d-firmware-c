/* ---------------------------------------------------------------------------
 * gui_rounded_rect.c — GuiRoundedRect widget class (vtable 0x105b4ef0, 0x10 bytes)
 *
 * Methods:
 *   gui_rounded_rect_new            @ 0x104955fe
 *   gui_rounded_rect_delete         @ 0x10495634
 *   gui_rounded_rect_clamp_min_size @ 0x1049566c
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_rounded_rect.h"

/* @k10d gui_rounded_rect_new @ 0x104955fe
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4ef0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiRoundedRect (0x10 bytes): heap-allocates when self is NULL,
 *   constructs GuiRect base, and installs GUI_VTABLE_ROUNDED_RECT.
 * @end */
GuiRoundedRect *gui_rounded_rect_new(GuiRoundedRect *self)
{
  if ((self != (GuiRoundedRect *)0) ||
      (self = (GuiRoundedRect *)heap_alloc((void *)0x10), self != (GuiRoundedRect *)0)) {
    gui_rect_new((cls_105b4bbc *)(void *)self);
    self->vtable = (const vtbl_entry *)GUI_VTABLE_ROUNDED_RECT;
  }
  return self;
}

/* @k10d gui_rounded_rect_delete @ 0x10495634
 * name: verified (structural evidence: restores vtable 0x105b4ef0; calls gui_rect_delete; frees on flags&1)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiRoundedRect: restores GUI_VTABLE_ROUNDED_RECT,
 *   destroys GuiRect base, and frees storage when (flags & 1) is set.
 * @end */
void gui_rounded_rect_delete(GuiRoundedRect *self, uint flags)
{
  if (self != (GuiRoundedRect *)0) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_ROUNDED_RECT;
    gui_rect_delete((cls_105b4bbc *)(void *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_rounded_rect_clamp_min_size @ 0x1049566c
 * name: verified (clamps width and height to minimum 8 pixels for rounded corners)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Enforces the 8x8 minimum bounding size required for rounded-rectangle rendering.
 * @end */
void gui_rounded_rect_clamp_min_size(GuiRoundedRect *self, ushort *width, ushort *height)
{
  (void)self;
  if (*width < 8) {
    *width = 8;
  }
  if (*height < 8) {
    *height = 8;
  }
}
