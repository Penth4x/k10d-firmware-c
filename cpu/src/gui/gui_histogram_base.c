/* ---------------------------------------------------------------------------
 * gui_histogram_base.c — GuiHistogramBase (vtable 0x105b3d34, 6 methods, Unit 189)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_histogram_base.h"

/* @k10d gui_histogram_base_new @ 0x1048d026
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105b3d34; returns param_1)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3d34 (vtable 0x105b3d34, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105b3d34; returns param_1
 * @end */
GuiHistogramBase *gui_histogram_base_new(GuiHistogramBase *self)
{
  GuiFilledRect *rect;

  if ((self != NULL) ||
      (self = (GuiHistogramBase *)heap_alloc((void *)0x34), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3d34/*ROM*/;
    self->data_src = 0;
    self->width = 0;
    self->height = 0;
    self->bar_color = 7;
    rect = (GuiFilledRect *)heap_alloc((void *)0x2c);
    if (rect != NULL) {
      gui_filled_rect_new(rect);
    }
    self->bar_rect = rect;
  }
  return self;
}

/* @k10d gui_histogram_base_new_init @ 0x1048d094
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105b3d34; returns param_1)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3d34 (vtable 0x105b3d34, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105b3d34; returns param_1
 * @end */
GuiHistogramBase *gui_histogram_base_new_init(GuiHistogramBase *self, int geom_src,
                                              uint32_t x, uint32_t y, uint32_t data_src,
                                              uint16_t width, uint16_t height,
                                              uint16_t bar_color,
                                              uint8_t alpha_en, uint8_t dirty)
{
  GuiFilledRect *rect;

  if ((self != NULL) ||
      (self = (GuiHistogramBase *)heap_alloc((void *)0x34), self != NULL)) {
    gui_drawable_new_init(&self->base, geom_src, x, y, alpha_en, dirty);
    self->base.vtable = (uint32_t)&DAT_105b3d34/*ROM*/;
    self->data_src = data_src;
    self->width = width;
    self->height = height;
    self->bar_color = bar_color;
    rect = (GuiFilledRect *)heap_alloc((void *)0x2c);
    if (rect != NULL) {
      gui_filled_rect_new(rect);
    }
    self->bar_rect = rect;
  }
  return self;
}

/* @k10d gui_histogram_base_delete @ 0x1048d126
 * name: verified (structural evidence: stores vtable 0x105b3d34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3d34 (vtable 0x105b3d34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3d34 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_histogram_base_delete(GuiHistogramBase *self, uint flags)
{
  GuiFilledRect *rect;

  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3d34/*ROM*/;
    rect = self->bar_rect;
    if (rect != NULL) {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)rect->base.vtable;
      (vt[1].fn)((int)vt[1].adj + (int)(uintptr_t)rect, 3);
    }
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_histogram_base_get_bounds @ 0x1048d17a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 189_settings_manager (address-natural: after gui_histogram_base_delete 0x1048d126)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_histogram_base_get_bounds(int out_rect, GuiHistogramBase *self)
{
  int next_off;
  int off;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t *copy_buf[5];
    uint32_t pt_obj[2];
    uint32_t rect_obj[4];
    uint32_t sz_obj[1];
    uint32_t sz_tail;
    uint8_t  tail_[4];
  } frame_;
  /* stk_frame (stack0xfffffff4, entry SP - 0xc) is a position in the same stock frame as frame_ (entry SP - 0x40), not a separate buffer */
  uint8_t *const stk_frame = (uint8_t *)&frame_ + 0x34;

  gui_point_new_default((GuiPoint *)(void *)frame_.pt_obj);
  gui_point_set((GuiPoint *)(void *)frame_.pt_obj, self->base.x, self->base.y);
  frame_.copy_buf[0] = (uint8_t *)0xffffffe8;
  gui_bounds_new_default((GuiBounds *)(void *)frame_.rect_obj);
  gui_bounds_set_origin((GuiBounds *)(void *)frame_.rect_obj, (const GuiPoint *)(const void *)frame_.pt_obj);
  gui_size_new_default((GuiSize *)(void *)frame_.sz_obj);
  gui_size_set((GuiSize *)(void *)frame_.sz_obj, self->width, self->height);
  gui_bounds_set_extent((GuiBounds *)(void *)frame_.rect_obj, (const GuiSize *)(const void *)frame_.sz_obj);
  frame_.copy_buf[0] = (stk_frame + 0x0) + (int)frame_.copy_buf[0];
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)((int)frame_.copy_buf + off) = *(uint32_t *)(frame_.copy_buf[0] + next_off);
    off = next_off;
  } while (next_off != 0);
  gui_size_delete((GuiSize *)(void *)frame_.sz_obj, 2);
  gui_bounds_delete((GuiBounds *)(void *)frame_.rect_obj, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.pt_obj, 2);
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)(next_off + out_rect) = *(uint32_t *)((int)frame_.copy_buf + off);
    off = next_off;
  } while (next_off != 0);
  return;
}

/* @k10d gui_histogram_base_set_data @ 0x1048d246
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 189_settings_manager (address-natural: after copy_struct_with_two_subobjects_1048d17c 0x1048d17c)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_histogram_base_set_data(GuiHistogramBase *self, uint32_t data_src, uint16_t bar_color)
{
  self->data_src = data_src;
  self->bar_color = bar_color;
  return;
}

/* @k10d gui_histogram_base_draw_bar @ 0x1048d250
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object stored at offset 0x30 of the input structure.
 * summary:
 *   The function first calls a helper at 0x1048cc66 with the object pointer and three
 *   parameters. It then dereferences the object's vtable pointer at offset 0x20, retrieves
 *   the function pointer at vtable offset 0x24, and performs a virtual call with a this-
 *   adjustment. Finally, it calls gui_filled_rect_draw_clipped with the object
 *   pointer and the constant 1.
 * @end */
void gui_histogram_base_draw_bar(GuiHistogramBase *self, uint32_t x, uint32_t y,
                                 uint32_t width, uint16_t height, uint16_t color_idx)
{
  vtbl_entry *vt;
  GuiFilledRect *rect = self->bar_rect;

  gui_drawable_set_geom(&rect->base, (int)(uintptr_t)&self->base.y_plane,
                        (uint16_t)x, (uint16_t)y,
                        self->base.alpha_en, self->base.dirty);
  vt = (vtbl_entry *)(uintptr_t)rect->base.vtable;
  (vt[4].fn)((int)(uintptr_t)rect + (int)vt[4].adj, width, height, color_idx);
  gui_filled_rect_draw_clipped(rect, 1);
  return;
}
