/* ---------------------------------------------------------------------------
 * gui_filled_rect.c — GuiFilledRect (vtable 0x105b3d9c, 11 methods, Units 189+190)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"
#include "gui_filled_rect.h"

/* @k10d gui_filled_rect_new @ 0x1048d2ba
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105b3d9c; returns param_1)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3d9c (vtable 0x105b3d9c, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105b3d9c; returns param_1
 * @end */
GuiFilledRect *gui_filled_rect_new(GuiFilledRect *self)
{
  if ((self != NULL) ||
      (self = (GuiFilledRect *)heap_alloc((void *)0x2c), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3d9c/*ROM*/;
    self->color_idx = 7;
    self->width = 0;
    self->height = 0;
  }
  return self;
}

/* @k10d gui_filled_rect_new_init @ 0x1048d300
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105b3d9c; returns param_1)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3d9c (vtable 0x105b3d9c, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105b3d9c; returns param_1
 * @end */
GuiFilledRect *gui_filled_rect_new_init(GuiFilledRect *self, void *geom_src,
                                        uint32_t x, uint32_t y,
                                        uint16_t width, uint16_t height,
                                        uint16_t color_idx,
                                        uint8_t alpha_en, uint8_t dirty)
{
  if ((self != NULL) ||
      (self = (GuiFilledRect *)heap_alloc((void *)0x2c), self != NULL)) {
    gui_drawable_new_init(&self->base, (int)(uintptr_t)geom_src, x, y, alpha_en, dirty);
    self->base.vtable = (uint32_t)&DAT_105b3d9c/*ROM*/;
    self->color_idx = color_idx;
    self->width = width;
    self->height = height;
  }
  return self;
}

/* @k10d gui_filled_rect_delete @ 0x1048d368
 * name: verified (structural evidence: stores vtable 0x105b3d9c to *this; heap_free(this) under (param_2 & 1))
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3d9c (vtable 0x105b3d9c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3d9c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_filled_rect_delete(GuiFilledRect *self, uint flags)
{
  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3d9c/*ROM*/;
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_filled_rect_draw @ 0x1048d3a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 5 of an embedded object when two flag fields are zero, otherwise
 *   calls a fallback handler.
 * summary:
 *   Checks that the int at offset 8 of param_1 is non-zero. If the low 5 bits of the first
 *   ushort are zero (or the ushort is zero) and the low 5 bits of the ushort at offset 0x26
 *   are also zero, it performs a virtual call to slot 5 (vtable offset 0x34) on the object
 *   pointer stored at offset 0x10, passing a this-adjusted pointer. In all other cases it
 *   calls gui_filled_rect_draw_sw. The function is virtual slot 2 of cls_105b3d9c.
 * @end */
void gui_filled_rect_draw(GuiFilledRect *self)
{
  if (self->base.y_plane != 0) {
    if (((self->base.x & 0x1f) == 0) || (self->base.x == 0)) {
      if ((self->width & 0x1f) == 0) {
        vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.vtable;
        (vt[6].fn)((int)(uintptr_t)self + (int)vt[6].adj);
      }
      else {
        gui_filled_rect_draw_sw(self);
      }
    }
    else {
      gui_filled_rect_draw_sw(self);
    }
  }
  return;
}

/* @k10d gui_filled_rect_get_bounds @ 0x1048d3e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 189_settings_manager (address-natural: after gui_filled_rect_draw 0x1048d3a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_filled_rect_get_bounds(int out_rect, GuiFilledRect *self)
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

/* @k10d gui_filled_rect_draw_clipped @ 0x1048d4b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper function when the integer at offset 4 of the passed structure is non-
 *   zero.
 * summary:
 *   Checks the 4-byte field at param_1 + 4. If it is not zero, calls
 *   gui_filled_rect_draw_sw with no arguments. Returns void. The role of the field and the
 *   callee is not determinable from the provided information.
 * @end */
void gui_filled_rect_draw_clipped(GuiFilledRect *self, uint32_t unused_flag)
{
  (void)unused_flag;
  if (self->base.y_plane != 0) {
    gui_filled_rect_draw_sw(self);
  }
  return;
}

/* @k10d gui_filled_rect_set_rect @ 0x1048d4c2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 189_settings_manager (address-natural: after gui_filled_rect_draw_clipped 0x1048d4b2)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_filled_rect_set_rect(GuiFilledRect *self, uint16_t width, uint16_t height, uint16_t color_idx)
{
  self->color_idx = color_idx;
  self->width = width;
  self->height = height;
  return;
}

/* @k10d gui_filled_rect_set_color @ 0x1048d4d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 189_settings_manager (address-natural: after gui_filled_rect_set_rect 0x1048d4c2)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_filled_rect_set_color(GuiFilledRect *self, uint16_t color_idx)
{
  self->color_idx = color_idx;
  return;
}

/* @k10d gui_filled_rect_set_size @ 0x1048d4d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 190_buffer_border_init (unit names are model-proposed)
 * purpose:
 *   Writes two 16-bit values into a structure at offsets 0x26 and 0x28.
 * summary:
 *   The function takes a base pointer in param_1 and stores param_2 and param_3 as 16-bit
 *   values at offsets 0x26 and 0x28 respectively. It has no callees and performs no other
 *   operations. The specific role of the structure or the meaning of these fields cannot be
 *   determined from the pseudocode alone.
 * @end */
void gui_filled_rect_set_size(GuiFilledRect *self, uint16_t width, uint16_t height)
{
  self->width = width;
  self->height = height;
  return;
}

/* @k10d gui_filled_rect_draw_hw @ 0x1048d4e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 190_buffer_border_init (unit names are model-proposed)
 * @end */
void gui_filled_rect_draw_hw(GuiFilledRect *self)
{
  int chroma_row_off;
  ushort x_pos;
  ushort surf_w;
  uint16_t rect_w;
  byte y_val;
  byte u_val;
  byte v_val;
  int half_surf_w;
  int half_x;
  uint y_pos;
  int y_base;
  int v_base;
  int u_base;
  int blitter_drv;
  uint16_t *args_h;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t arg_words[2];
    uint8_t  pad_0_[16];
    int      alpha_base;
    uint8_t  tail_[16];
  } frame_;

  args_h = (uint16_t *)frame_.arg_words;
  y_base = osd_blitter_get_sensor();
  blitter_drv = *(int *)(y_base + 4);
  y_base = (uint)self->color_idx * 3;
  y_val = (DAT_105984dc/*ROM*/)[y_base];
  u_val = DAT_105984de[y_base];
  v_val = DAT_105984dd[y_base];
  y_base = (int)self->base.y_plane;
  u_base = (int)self->base.u_plane;
  if ((u_base == 0) && (self->base.v_plane == 0)) {
    u_base = (uint)self->base.surf_w * (uint)self->base.surf_h + y_base;
    frame_.alpha_base = ((int)(uint)self->base.surf_w >> 1) *
                        ((int)(uint)self->base.surf_h >> 1);
    v_base = u_base + frame_.alpha_base;
    frame_.alpha_base = frame_.alpha_base + v_base;
  }
  else {
    v_base = (int)self->base.v_plane;
    frame_.alpha_base = (int)self->base.alpha_plane;
  }
  y_pos = (uint)self->base.y;
  surf_w = self->base.surf_w;
  x_pos = self->base.x;
  half_surf_w = (int)(uint)surf_w >> 1;
  chroma_row_off = ((int)y_pos >> 1) * half_surf_w;
  half_x = (int)(uint)x_pos >> 1;
  rect_w = self->width;
  args_h[1] = self->height;
  args_h[3] = surf_w;
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(blitter_drv), y_pos * surf_w + y_base + (uint)x_pos,
                                    (ushort)y_val, rect_w, args_h[1], args_h[3]);
  x_pos = self->width;
  surf_w = self->base.surf_w;
  ((int16_t *)args_h)[1] = (short)((int)(uint)self->height >> 1);
  ((int16_t *)args_h)[3] = (short)((int)(uint)surf_w >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(blitter_drv), u_base + chroma_row_off + half_x,
                                    (ushort)u_val, (short)((int)(uint)x_pos >> 1),
                                    args_h[1], args_h[3]);
  x_pos = self->width;
  surf_w = self->base.surf_w;
  ((int16_t *)args_h)[1] = (short)((int)(uint)self->height >> 1);
  ((int16_t *)args_h)[3] = (short)((int)(uint)surf_w >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(blitter_drv), chroma_row_off + v_base + half_x,
                                    (ushort)v_val, (short)((int)(uint)x_pos >> 1),
                                    args_h[1], args_h[3]);
  if (self->base.alpha_en != 0) {
    x_pos = self->width;
    surf_w = self->base.surf_w;
    args_h[1] = self->height;
    ((int16_t *)args_h)[3] = (short)((int)(uint)surf_w >> 1);
    osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(blitter_drv), y_pos * half_surf_w + frame_.alpha_base + half_x,
                                      0xee, (short)((int)(uint)x_pos >> 1),
                                      args_h[1], args_h[3]);
  }
  return;
}

/* @k10d gui_filled_rect_draw_sw @ 0x1048d63c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 190_buffer_border_init (unit names are model-proposed)
 * @end */
void gui_filled_rect_draw_sw(GuiFilledRect *self)
{
  int chroma_row_off;
  uint8_t y_val;
  uint8_t u_val;
  uint8_t v_val;
  int half_x;
  uint8_t *dst_p;
  int half_surf_w;
  uint rect_w;
  uint8_t *y_ptr;
  uint row_cnt;
  int row;
  int col;
  uint8_t *alpha_ptr;
  uint8_t *v_ptr;
  int u_base;
  uint8_t *u_ptr;

  u_base = (int)self->base.u_plane;
  if ((u_base == 0) && (self->base.v_plane == 0)) {
    u_base = (uint)self->base.surf_w * (uint)self->base.surf_h + (int)self->base.y_plane;
    row = ((int)(uint)self->base.surf_w >> 1) * ((int)(uint)self->base.surf_h >> 1);
    col = u_base + row;
    row = row + col;
  }
  else {
    col = (int)self->base.v_plane;
    row = (int)self->base.alpha_plane;
  }
  row_cnt = (uint)self->base.y;
  y_ptr = (uint8_t *)(row_cnt * self->base.surf_w + (int)self->base.y_plane + (uint)self->base.x);
  half_surf_w = (int)(uint)self->base.surf_w >> 1;
  chroma_row_off = ((int)row_cnt >> 1) * half_surf_w;
  half_x = (int)(uint)self->base.x >> 1;
  u_ptr = (uint8_t *)(u_base + chroma_row_off + half_x);
  v_ptr = (uint8_t *)(chroma_row_off + col + half_x);
  alpha_ptr = (uint8_t *)(row_cnt * half_surf_w + row + half_x);
  u_base = (uint)self->color_idx * 3;
  y_val = (DAT_105984dc/*ROM*/)[u_base];
  u_val = DAT_105984de[u_base];
  v_val = DAT_105984dd[u_base];
  rect_w = (uint)self->width;
  row_cnt = (uint)self->height;
  u_base = 0;
  if (row_cnt != 0) {
    do {
      row = 0;
      dst_p = y_ptr;
      if (rect_w != 0) {
        do {
          *dst_p = y_val;
          row = row + 1;
          dst_p = dst_p + 1;
        } while (row < (int)rect_w);
      }
      y_ptr = y_ptr + self->base.surf_w;
      u_base = u_base + 1;
    } while (u_base < (int)row_cnt);
  }
  row = 0;
  u_base = (int)rect_w >> 1;
  if ((int)row_cnt >> 1 != 0) {
    do {
      col = 0;
      y_ptr = u_ptr;
      dst_p = v_ptr;
      if (u_base != 0) {
        do {
          *y_ptr = u_val;
          y_ptr = y_ptr + 1;
          *dst_p = v_val;
          col = col + 1;
          dst_p = dst_p + 1;
        } while (col < u_base);
      }
      row = row + 1;
      u_ptr = u_ptr + ((int)(uint)self->base.surf_w >> 1);
      v_ptr = v_ptr + ((int)(uint)self->base.surf_w >> 1);
    } while (row < (int)row_cnt >> 1);
  }
  if ((self->base.alpha_en != 0) && (row = 0, row_cnt != 0)) {
    do {
      col = 0;
      v_ptr = alpha_ptr;
      if (u_base != 0) {
        do {
          *v_ptr = 0xee;
          col = col + 1;
          v_ptr = v_ptr + 1;
        } while (col < u_base);
      }
      alpha_ptr = alpha_ptr + ((int)(uint)self->base.surf_w >> 1);
      row = row + 1;
    } while (row < (int)row_cnt);
  }
  return;
}
