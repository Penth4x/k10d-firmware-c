/* ---------------------------------------------------------------------------
 * gui_rect_frame.c — GuiRectFrame class (vtable 0x105b3cfc, 5 methods, Unit 187)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_filled_rect.h"
#include "gui_rect_frame.h"

/* @k10d gui_rect_frame_new @ 0x1048cc9e
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b3cfc; returns param_1)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3cfc (vtable 0x105b3cfc, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b3cfc; returns param_1
 * @end */
GuiRectFrame *gui_rect_frame_new(GuiRectFrame *self)
{
  if ((self != (GuiRectFrame *)0x0) ||
      (self = (GuiRectFrame *)heap_alloc((void *)sizeof(GuiRectFrame)),
       self != (GuiRectFrame *)0x0)) {
    gui_filled_rect_new((GuiFilledRect *)(uintptr_t)((cls_105b3d9c *)self));
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3cfc/*ROM*/;
    self->border_width = 4;
  }
  return self;
}

/* @k10d gui_rect_frame_new_init @ 0x1048ccda
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b3cfc; returns param_1)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3cfc (vtable 0x105b3cfc, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b3cfc; returns param_1
 * @end */
GuiRectFrame *gui_rect_frame_new_init(GuiRectFrame *self, void *geom_src, uint32_t x, uint32_t y,
                                      uint32_t w, uint32_t h, uint16_t border_w, uint32_t arg8,
                                      byte color_a, byte color_b)
{
  uint8_t arg_buf[20];

  (void)w;
  (void)h;
  (void)arg8;
  if ((self != (GuiRectFrame *)0x0) ||
      (self = (GuiRectFrame *)heap_alloc((void *)sizeof(GuiRectFrame)),
       self != (GuiRectFrame *)0x0)) {
    *(ushort *)(arg_buf + 2) = (ushort)color_a;
    *(ushort *)(arg_buf + 6) = (ushort)color_b;
    *(uint16_t *)(arg_buf + 10) = 7;
    arg_buf[0xf] = 1;
    arg_buf[0x13] = 0;
    gui_filled_rect_new_init((GuiFilledRect *)(uintptr_t)((int)(uintptr_t)self), geom_src, x, y,
                       *(uint16_t *)(arg_buf + 2), *(uint16_t *)(arg_buf + 6),
                       *(uint16_t *)(arg_buf + 10), arg_buf[0xf], arg_buf[0x13]);
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3cfc/*ROM*/;
    self->border_width = border_w;
  }
  return self;
}

/* @k10d gui_rect_frame_delete @ 0x1048cd48
 * name: verified (structural evidence: stores vtable 0x105b3cfc to *this; heap_free(this) under (param_2 & 1))
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3cfc (vtable 0x105b3cfc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3cfc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_rect_frame_delete(GuiRectFrame *self, uint flags)
{
  if (self != (GuiRectFrame *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3cfc/*ROM*/;
    gui_filled_rect_delete((GuiFilledRect *)(uintptr_t)((cls_105b3d9c *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_rect_frame_draw @ 0x1048cd80
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper four times to update position fields at the corners of a rectangular
 *   region defined by the object's fields.
 * summary:
 *   The function checks that two fields (param_1+2 and param_1[0x16]) are non-zero before
 *   proceeding. It then calls gui_rect_frame_fill_yuv420 four times, passing combinations of
 *   the object's fields (indices 0, 1, 0x13, 0x14, 0x16) as arguments. The arguments
 *   include computed values like (field1 + field0x14 - field0x16) and (field0 + field0x13 -
 *   field0x16), suggesting it is calculating and setting coordinates for the four corners
 *   of a rectangle or region. The object is a 0x30-byte class instance, and this is virtual
 *   slot 2.
 * @end */
void gui_rect_frame_draw(GuiRectFrame *self)
{
  ushort rx;
  ushort ry;
  ushort rh;
  ushort bw;
  ushort rw;
  uint16_t *arg_h;
  uint32_t stk_arg[1];

  arg_h = (uint16_t *)stk_arg;
  if ((self->base.y_plane != 0) && (self->border_width != 0)) {
    gui_rect_frame_fill_yuv420(self, (int)(uint)self->base.x, (int)(uint)self->base.y,
                               (int)(uint)self->width, self->border_width);
    ry = self->base.y;
    rh = self->height;
    bw = self->border_width;
    rw = self->width;
    rx = self->base.x;
    arg_h[1] = bw;
    gui_rect_frame_fill_yuv420(self, (int)(uint)rx,
                               (int)(((uint)ry + (uint)rh) - (uint)bw & 0xffff),
                               (int)(uint)rw, arg_h[1]);
    ry = self->base.y;
    bw = self->border_width;
    rx = self->base.x;
    arg_h[1] = self->height;
    gui_rect_frame_fill_yuv420(self, (int)(uint)rx, (int)(uint)ry, (int)(uint)bw, arg_h[1]);
    rw = self->width;
    bw = self->border_width;
    ry = self->base.y;
    rx = self->base.x;
    arg_h[1] = self->height;
    gui_rect_frame_fill_yuv420(self, (int)(((uint)rx + (uint)rw) - (uint)bw & 0xffff),
                               (int)(uint)ry, (int)(uint)bw, arg_h[1]);
  }
}

/* @k10d gui_rect_frame_get_bounds @ 0x1048ce08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 187_settings_manager (address-natural: after gui_rect_frame_draw 0x1048cd80)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_rect_frame_get_bounds(int out_rect, GuiRectFrame *self)

{
  uint16_t *self_u16 = (uint16_t *)self;
  int next;
  int off;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t* ptr_slots[5];
    uint32_t pt_buf[2];
    uint32_t rect_buf[4];
    uint32_t tail_buf[1];
    uint32_t tail_word;
    uint8_t tail_[4];
  } frame_;
  /* stk_frame (stack0xfffffff4, entry SP - 0xc) is a position in the same stock frame as frame_ (entry SP - 0x40), not a separate buffer */
  uint8_t *const stk_frame = (uint8_t *)&frame_ + 0x34;
  gui_point_new_default((GuiPoint *)(void *)frame_.pt_buf);
  gui_point_set((GuiPoint *)(void *)frame_.pt_buf, *self_u16, self_u16[1]);
  frame_.ptr_slots[0] = (uint8_t *)0xffffffe8;
  gui_bounds_new_default((GuiBounds *)(void *)frame_.rect_buf);
  gui_bounds_set_origin((GuiBounds *)(void *)frame_.rect_buf, (const GuiPoint *)(const void *)frame_.pt_buf);
  gui_size_new_default((GuiSize *)(void *)frame_.tail_buf);
  gui_size_set((GuiSize *)(void *)frame_.tail_buf, self_u16[0x13], self_u16[0x14]);
  gui_bounds_set_extent((GuiBounds *)(void *)frame_.rect_buf, (const GuiSize *)(const void *)frame_.tail_buf);
  frame_.ptr_slots[0] = ((uint8_t *)stk_frame + 0x0) + (int)frame_.ptr_slots[0];
  off = 0x10;
  do {
    next = off + -4;
    *(uint32_t *)((int)frame_.ptr_slots + off) = *(uint32_t *)(frame_.ptr_slots[0] + next);
    off = next;
  } while (next != 0);
  gui_size_delete((GuiSize *)(void *)frame_.tail_buf, 2);
  gui_bounds_delete((GuiBounds *)(void *)frame_.rect_buf, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.pt_buf, 2);
  off = 0x10;
  do {
    next = off + -4;
    *(uint32_t *)(next + out_rect) = *(uint32_t *)((int)frame_.ptr_slots + off);
    off = next;
  } while (next != 0);
  return;
}

/* @k10d gui_rect_frame_set_size_color @ 0x1048ced4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 188_memory_pattern_writer (unit names are model-proposed)
 * @end */
void gui_rect_frame_set_size_color(GuiRectFrame *self, uint16_t width, uint16_t height,
                                   uint16_t border_width, uint16_t fill_color)
{
  self->width = width;
  self->height = height;
  self->border_width = border_width;
  self->fill_color = fill_color;
}

/* @k10d gui_rect_frame_set_border_width @ 0x1048ceec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 188_memory_pattern_writer (unit names are model-proposed)
 * @end */
void gui_rect_frame_set_border_width(GuiRectFrame *self, uint16_t border_width)
{
  self->border_width = border_width;
}

/* @k10d gui_rect_frame_fill_yuv420 @ 0x1048cef2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 188_memory_pattern_writer (unit names are model-proposed)
 * purpose:
 *   Writes a 3-byte Bayer pattern and a 0xee fill byte into a memory region defined by a
 *   descriptor struct.
 * summary:
 *   The function interprets param_1 as a descriptor containing width (0x14), height (0x16),
 *   and offset (0x4) fields. It calculates row pointers and writes three specific bytes
 *   (from DAT_105984dc) across the first half of the width, and a 0xee byte across the
 *   second half if a flag at 0x18 is set. This behavior is consistent with initializing a
 *   Bayer sensor buffer or test pattern.
 * @end */
void gui_rect_frame_fill_yuv420(GuiRectFrame *self, int x, int y, int w, ushort h)
{
  int chroma_row_off;
  uint8_t y_val;
  uint8_t cr_val;
  uint8_t cb_val;
  int half_x;
  uint h_u32;
  uint8_t *dst_p;
  uint8_t *y_row;
  int half_stride;
  int v_base;
  int u_base;
  uint8_t *a_row;
  int a_base;
  uint8_t *v_row;
  uint8_t *u_row;
  int row;
  int col;
  int half_w;

  u_base = (int)self->base.u_plane;
  if ((u_base == 0) && (self->base.v_plane == 0)) {
    u_base = (int)((uint)self->base.surf_w * (uint)self->base.surf_h + self->base.y_plane);
    a_base = ((int)(uint)self->base.surf_w >> 1) * ((int)(uint)self->base.surf_h >> 1);
    v_base = u_base + a_base;
    a_base = a_base + v_base;
  }
  else {
    v_base = (int)self->base.v_plane;
    a_base = (int)self->base.alpha_plane;
  }
  y_row = (uint8_t *)(y * (int)(uint)self->base.surf_w + (int)self->base.y_plane + x);
  half_stride = (int)(uint)self->base.surf_w >> 1;
  chroma_row_off = (y >> 1) * half_stride;
  half_x = x >> 1;
  u_row = (uint8_t *)(u_base + chroma_row_off + half_x);
  v_row = (uint8_t *)(chroma_row_off + v_base + half_x);
  a_row = (uint8_t *)(y * half_stride + a_base + half_x);
  u_base = (int)(uint)self->fill_color * 3;
  y_val = (DAT_105984dc/*ROM*/)[u_base];
  cr_val = DAT_105984de[u_base];
  cb_val = DAT_105984dd[u_base];
  h_u32 = (uint)h;
  row = 0;
  if (h_u32 != 0) {
    do {
      col = 0;
      dst_p = y_row;
      if (0 < w) {
        do {
          *dst_p = y_val;
          col = col + 1;
          dst_p = dst_p + 1;
        } while (col < w);
      }
      y_row = y_row + self->base.surf_w;
      row = row + 1;
    } while (row < (int)h_u32);
  }
  row = 0;
  half_w = w >> 1;
  if ((int)h_u32 >> 1 != 0) {
    do {
      col = 0;
      y_row = u_row;
      dst_p = v_row;
      if (0 < half_w) {
        do {
          *y_row = cr_val;
          y_row = y_row + 1;
          *dst_p = cb_val;
          col = col + 1;
          dst_p = dst_p + 1;
        } while (col < half_w);
      }
      row = row + 1;
      col = (int)(uint)self->base.surf_w >> 1;
      u_row = u_row + col;
      v_row = v_row + col;
    } while (row < (int)h_u32 >> 1);
  }
  if ((self->base.alpha_en != 0) && (row = 0, h_u32 != 0)) {
    do {
      col = 0;
      v_row = a_row;
      if (0 < half_w) {
        do {
          *v_row = 0xee;
          col = col + 1;
          v_row = v_row + 1;
        } while (col < half_w);
      }
      a_row = a_row + ((int)(uint)self->base.surf_w >> 1);
      row = row + 1;
    } while (row < (int)h_u32);
  }
}
