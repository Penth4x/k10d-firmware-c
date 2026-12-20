/* ---------------------------------------------------------------------------
 * gui_slider_bar.c — GuiSliderBar (vtable 0x105b3ec0, 7 methods, Unit 191)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_slider_bar.h"

/* @k10d gui_slider_bar_new @ 0x1048e9d6
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b3ec0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ec0 (vtable 0x105b3ec0, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b3ec0; returns param_1
 * @end */
GuiSliderBar *gui_slider_bar_new(GuiSliderBar *self)
{
  ushort x_pos;
  ushort y_pos;

  if ((self != NULL) ||
      (self = (GuiSliderBar *)heap_alloc((void *)0x30), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3ec0/*ROM*/;
    self->value = 0;
    self->max_val = 0;
    self->track_icon = NULL;
    self->thumb_rect = NULL;
    x_pos = self->base.x;
    y_pos = self->base.y;
    self->track_icon = gui_rle_icon_new_init(NULL, &self->base.y_plane,
                                             (uint)x_pos, (uint)y_pos,
                                             0x103, 1, 0);
    x_pos = self->base.x;
    y_pos = self->base.y;
    self->thumb_rect = gui_filled_rect_new_init(NULL, &self->base.y_plane,
                                                (uint)x_pos, (uint)y_pos,
                                                8, 0x18, 2, 1, 0);
  }
  return self;
}

/* @k10d gui_slider_bar_new_init @ 0x1048ea7e
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b3ec0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ec0 (vtable 0x105b3ec0, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b3ec0; returns param_1
 * @end */
GuiSliderBar *gui_slider_bar_new_init(GuiSliderBar *self, int geom_src,
                                      uint32_t x, uint32_t y,
                                      ushort value, ushort max_val,
                                      uint8_t alpha_en, uint8_t dirty)
{
  ushort x_pos;
  ushort y_pos;
  uint8_t a_en;
  uint8_t d_flg;

  if ((self != NULL) ||
      (self = (GuiSliderBar *)heap_alloc((void *)0x30), self != NULL)) {
    gui_drawable_new_init(&self->base, geom_src, x, y, alpha_en, dirty);
    self->base.vtable = (uint32_t)&DAT_105b3ec0/*ROM*/;
    self->value = value;
    self->max_val = max_val;
    self->track_icon = NULL;
    self->thumb_rect = NULL;
    y_pos = self->base.y;
    a_en = self->base.alpha_en;
    d_flg = self->base.dirty;
    x_pos = self->base.x;
    self->track_icon = gui_rle_icon_new_init(NULL, &self->base.y_plane,
                                             (uint)x_pos, (uint)y_pos,
                                             0x103, a_en, d_flg);
    x_pos = self->base.x;
    y_pos = self->base.y;
    self->thumb_rect = gui_filled_rect_new_init(NULL, &self->base.y_plane,
                                                (uint)x_pos, (uint)y_pos,
                                                8, 0x18, 2, 1, 0);
  }
  return self;
}

/* @k10d gui_slider_bar_delete @ 0x1048eb4e
 * name: verified (structural evidence: stores vtable 0x105b3ec0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3ec0 (vtable 0x105b3ec0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3ec0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_slider_bar_delete(GuiSliderBar *self, uint flags)
{
  GuiFilledRect *thumb;
  GuiRleIcon *track;

  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3ec0/*ROM*/;
    thumb = self->thumb_rect;
    if (thumb != NULL) {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)thumb->base.vtable;
      (vt[1].fn)((int)vt[1].adj + (int)(uintptr_t)thumb, 3);
    }
    track = self->track_icon;
    if (track != NULL) {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)track->base.vtable;
      (vt[1].fn)((int)vt[1].adj + (int)(uintptr_t)track, 3);
    }
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_slider_bar_draw @ 0x1048ebbe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Invokes gui_slider_bar_render when the object's 4th field (offset +4) is non-
 *   zero.
 * summary:
 *   Checks the int at param_1+4; if it is not zero, calls the single callee
 *   gui_slider_bar_render. This is virtual slot 2 of cls_105b3ec0. No other side
 *   effects or globals are touched.
 * @end */
void gui_slider_bar_draw(GuiSliderBar *self)
{
  if (self->base.y_plane != 0) {
    gui_slider_bar_render(self);
  }
  return;
}

/* @k10d gui_slider_bar_get_bounds @ 0x1048ebce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_slider_bar_draw 0x1048ebbe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_slider_bar_get_bounds(int out_rect, GuiSliderBar *self)
{
  int off;
  int next_off;
  uint32_t rect_buf[5];
  GuiRleIcon *track = self->track_icon;
  vtbl_entry *vt = (vtbl_entry *)(uintptr_t)track->base.vtable;

  (vt[3].fn)(rect_buf + 1, (int)(uintptr_t)track + (int)vt[3].adj);
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)(next_off + out_rect) = *(uint32_t *)((int)rect_buf + off);
    off = next_off;
  } while (next_off != 0);
  return;
}

/* @k10d gui_slider_bar_set_range @ 0x1048ec0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_slider_bar_set_range(GuiSliderBar *self, uint16_t value, uint16_t max_val)
{
  self->value = value;
  self->max_val = max_val;
  return;
}

/* @k10d gui_slider_bar_render @ 0x1048ec14
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Computes a scaled index based on a counter and writes it via a helper, then calls a
 *   second helper.
 * summary:
 *   The function reads several fields from a structure pointed to by param_1. It first
 *   calls 0x1048cc66 with initial values, then performs a virtual call on an object found
 *   at param_1+0x14. It then calculates a new value (uVar3) based on param_1[0x12] and
 *   param_1[0x13], applying a scaling factor if the index is within bounds. This calculated
 *   value is passed to 0x1048cc66 again. Finally, it calls
 *   gui_filled_rect_draw_clipped with the value at param_1+0x16 and the constant
 *   1. The logic suggests updating a position or offset within a range defined by
 *   param_1[0x13].
 * @end */
void gui_slider_bar_render(GuiSliderBar *self)
{
  ushort max_steps;
  uint8_t dirty_flag;
  uint thumb_x;
  GuiFilledRect *thumb;
  short thumb_y;
  vtbl_entry *vt;
  GuiRleIcon *track = self->track_icon;

  max_steps = self->max_val;
  gui_drawable_set_geom(&track->base, (int)(uintptr_t)&self->base.y_plane,
                        self->base.x, self->base.y,
                        self->base.alpha_en, self->base.dirty);
  vt = (vtbl_entry *)(uintptr_t)track->base.vtable;
  (vt[2].fn)((int)(uintptr_t)track + (int)vt[2].adj);
  thumb_x = (uint)self->value;
  if (thumb_x == 0) {
    thumb = self->thumb_rect;
    thumb_y = (short)(self->base.y + 0x14);
    thumb_x = (uint)self->base.x;
  }
  else if (thumb_x == (uint)(self->max_val - 1)) {
    thumb = self->thumb_rect;
    thumb_y = (short)(self->base.y + 0x14);
    thumb_x = (uint)(ushort)(self->base.x + 0xe8);
  }
  else {
    if ((thumb_x == 0) || ((int)(self->max_val - 1) <= (int)thumb_x)) {
      goto draw_thumb;
    }
    thumb = self->thumb_rect;
    thumb_x = ((0xf0 / (int)(max_steps - 1) & 0xffffU) * thumb_x + (uint)self->base.x) - 4 & 0xffff;
    thumb_y = (short)(self->base.y + 0x14);
  }
  dirty_flag = self->base.dirty;
  gui_drawable_set_geom(&thumb->base, (int)(uintptr_t)&self->base.y_plane,
                        (uint16_t)thumb_x, (uint16_t)thumb_y,
                        self->base.alpha_en, dirty_flag);
draw_thumb:
  gui_filled_rect_draw_clipped(self->thumb_rect, 1);
  return;
}
