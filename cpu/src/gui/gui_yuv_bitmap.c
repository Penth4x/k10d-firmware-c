/* ---------------------------------------------------------------------------
 * gui_yuv_bitmap.c — GuiYuvBitmap (vtable 0x105b3e0c, 9 methods, Unit 191)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"
#include "gui_yuv_bitmap.h"

/* @k10d gui_yuv_bitmap_new @ 0x1048d774
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b3e0c; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3e0c (vtable 0x105b3e0c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b3e0c; returns param_1
 * @end */
GuiYuvBitmap *gui_yuv_bitmap_new(GuiYuvBitmap *self)
{
  if ((self != NULL) ||
      (self = (GuiYuvBitmap *)heap_alloc((void *)0x28), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3e0c/*ROM*/;
    self->img_desc = 0;
  }
  return self;
}

/* @k10d gui_yuv_bitmap_new_init @ 0x1048d7b0
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b3e0c; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3e0c (vtable 0x105b3e0c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b3e0c; returns param_1
 * @end */
GuiYuvBitmap *gui_yuv_bitmap_new_init(GuiYuvBitmap *self, int geom_src,
                                      uint32_t x, uint32_t y, uint32_t img_desc,
                                      uint8_t alpha_en, uint8_t dirty)
{
  if ((self != NULL) ||
      (self = (GuiYuvBitmap *)heap_alloc((void *)0x28), self != NULL)) {
    gui_drawable_new_init(&self->base, geom_src, x, y, alpha_en, dirty);
    self->base.vtable = (uint32_t)&DAT_105b3e0c/*ROM*/;
    self->img_desc = img_desc;
  }
  return self;
}

/* @k10d gui_yuv_bitmap_delete @ 0x1048d80c
 * name: verified (structural evidence: stores vtable 0x105b3e0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3e0c (vtable 0x105b3e0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3e0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_yuv_bitmap_delete(GuiYuvBitmap *self, uint flags)
{
  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3e0c/*ROM*/;
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_yuv_bitmap_draw @ 0x1048d844
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Invokes a helper when two non-zero fields at offsets 4 and 0x24 of the object are both
 *   set.
 * summary:
 *   Checks that the int at param_1+4 and the int at param_1+0x24 are both non-zero. If so,
 *   it calls gui_yuv_bitmap_draw_hw with no arguments. This is virtual slot 2 of
 *   cls_105b3e0c. No other side effects are visible in the pseudocode.
 * @end */
void gui_yuv_bitmap_draw(GuiYuvBitmap *self)
{
  if ((self->base.y_plane != 0) && (self->img_desc != 0)) {
    gui_yuv_bitmap_draw_hw(self);
  }
  return;
}

/* @k10d gui_yuv_bitmap_get_bounds @ 0x1048d85c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_yuv_bitmap_draw 0x1048d844)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_yuv_bitmap_get_bounds(int out_rect, GuiYuvBitmap *self)
{
  int desc_addr;
  int next_off;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t *copy_buf[5];
    uint32_t  pt_obj[1];
    uint32_t  rect_obj[5];
    uint32_t  sz_obj[2];
    uint8_t   tail_[4];
  } frame_;

  gui_point_new_default((GuiPoint *)(void *)frame_.pt_obj);
  gui_point_set((GuiPoint *)(void *)frame_.pt_obj, self->base.x, self->base.y);
  frame_.copy_buf[0] = frame_.rect_obj + 1;
  gui_bounds_new_default((GuiBounds *)(void *)(uintptr_t)(frame_.copy_buf[0]));
  gui_bounds_set_origin((GuiBounds *)(void *)(uintptr_t)(frame_.copy_buf[0]), (const GuiPoint *)(const void *)frame_.pt_obj);
  gui_size_new_default((GuiSize *)(void *)frame_.sz_obj);
  desc_addr = (int)self->img_desc;
  if (desc_addr != 0) {
    gui_size_set((GuiSize *)(void *)frame_.sz_obj, *(uint16_t *)(desc_addr + 0xc), *(uint16_t *)(desc_addr + 0xe));
  }
  gui_bounds_set_extent((GuiBounds *)(void *)(uintptr_t)(frame_.copy_buf[0]), (const GuiSize *)(const void *)frame_.sz_obj);
  desc_addr = 0x10;
  do {
    next_off = desc_addr + -4;
    *(uint32_t *)((int)frame_.copy_buf + desc_addr) = *(uint32_t *)((int)frame_.rect_obj + desc_addr);
    desc_addr = next_off;
  } while (next_off != 0);
  gui_size_delete((GuiSize *)(void *)frame_.sz_obj, 2);
  gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(frame_.copy_buf[0]), 2);
  gui_point_delete((GuiPoint *)(void *)frame_.pt_obj, 2);
  desc_addr = 0x10;
  do {
    next_off = desc_addr + -4;
    *(uint32_t *)(next_off + out_rect) = *(uint32_t *)((int)frame_.copy_buf + desc_addr);
    desc_addr = next_off;
  } while (next_off != 0);
  return;
}

/* @k10d gui_yuv_bitmap_draw_clipped @ 0x1048d928
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Calls a helper function if the second field of the passed structure is non-zero.
 * summary:
 *   Checks the integer at offset 4 of the object pointed to by param_1. If it is not zero,
 *   it invokes gui_yuv_bitmap_draw_sw with no arguments. The function returns void and has
 *   no other side effects.
 * @end */
void gui_yuv_bitmap_draw_clipped(GuiYuvBitmap *self)
{
  if (self->base.y_plane != 0) {
    gui_yuv_bitmap_draw_sw(self);
  }
  return;
}

/* @k10d gui_yuv_bitmap_set_desc @ 0x1048d938
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_yuv_bitmap_set_desc(GuiYuvBitmap *self, uint32_t img_desc)
{
  self->img_desc = img_desc;
  return;
}

/* @k10d gui_yuv_bitmap_draw_hw @ 0x1048d93e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_yuv_bitmap_draw_hw(GuiYuvBitmap *self)

{
  ushort *self_h = (ushort *)self;
  int reg_2;
  ushort reg_14;
  ushort reg_15;
  ushort reg_16;
  ushort reg_17;
  uint16_t reg_18;
  uint16_t reg_19;
  uint32_t reg_20;
  uint32_t reg_21;
  uint32_t reg_12;
  int reg_3;
  int reg_4;
  int reg_5;
  uint reg_13;
  int reg_6;
  int reg_7;
  int reg_8;
  int reg_9;
  uint32_t *reg_10;
  uint16_t *reg_11;
  uint32_t reg_1[3];
  
  
  reg_11 = (uint16_t *)reg_1;
  reg_6 = osd_blitter_get_sensor();
  reg_6 = *(int *)(reg_6 + 4);
  reg_10 = *(uint32_t **)(self_h + 0x12);
  reg_20 = *reg_10;
  reg_21 = reg_10[1];
  reg_12 = reg_10[2];
  reg_15 = *(ushort *)(reg_10 + 3);
  reg_16 = *(ushort *)((int)reg_10 + 0xe);
  reg_4 = *(int *)(self_h + 2);
  reg_8 = *(int *)(self_h + 4);
  if ((reg_8 == 0) && (*(int *)(self_h + 6) == 0)) {
    reg_8 = (uint)self_h[10] * (uint)self_h[0xb] + reg_4;
    reg_9 = ((int)(uint)self_h[10] >> 1) * ((int)(uint)self_h[0xb] >> 1);
    reg_7 = reg_8 + reg_9;
    reg_9 = reg_9 + reg_7;
  }
  else {
    reg_7 = *(int *)(self_h + 6);
    reg_9 = *(int *)(self_h + 8);
  }
  reg_13 = (uint)self_h[1];
  reg_17 = self_h[10];
  reg_5 = (int)(uint)reg_17 >> 1;
  reg_14 = *self_h;
  reg_2 = ((int)reg_13 >> 1) * reg_5;
  reg_3 = (int)(uint)reg_14 >> 1;
  reg_11[1] = reg_16;
  reg_11[3] = reg_15;
  reg_11[5] = reg_17;
  osd_display_driver_blit_plane((OsdDisplayDriver *)(uintptr_t)(reg_6),reg_20,reg_13 * reg_17 + reg_4 + (uint)reg_14,reg_15,reg_11[1]
               ,reg_11[3],reg_11[5]);
  reg_19 = (uint16_t)((int)(uint)reg_15 >> 1);
  reg_15 = self_h[10];
  reg_18 = (uint16_t)((int)(uint)reg_16 >> 1);
  reg_11[1] = reg_18;
  reg_11[3] = reg_19;
  ((int16_t *)reg_11)[5] = (short)((int)(uint)reg_15 >> 1);
  osd_display_driver_blit_plane((OsdDisplayDriver *)(uintptr_t)(reg_6),reg_21,reg_8 + reg_2 + reg_3,reg_19,reg_11[1],
               reg_11[3],reg_11[5]);
  reg_15 = self_h[10];
  reg_11[1] = reg_18;
  reg_11[3] = reg_19;
  ((int16_t *)reg_11)[5] = (short)((int)(uint)reg_15 >> 1);
  osd_display_driver_blit_plane((OsdDisplayDriver *)(uintptr_t)(reg_6),reg_12,reg_2 + reg_7 + reg_3,reg_19,reg_11[1],
               reg_11[3],reg_11[5]);
  if (*(char *)(self_h + 0xc) != '\0') {
    reg_15 = self_h[10];
    reg_11[1] = reg_16;
    ((int16_t *)reg_11)[3] = (short)((int)(uint)reg_15 >> 1);
    osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_6),reg_13 * reg_5 + reg_9 + reg_3,0xee,reg_19,reg_11[1],
                 reg_11[3]);
  }
  return;
}

/* @k10d gui_yuv_bitmap_draw_sw @ 0x1048da82
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deinterlaces a source frame by copying even lines to Y and odd lines to U/V planes.
 * summary:
 *   The function takes a descriptor in param_1 containing source/destination pointers and
 *   dimensions. It iterates over rows, copying the first half of each source line to a
 *   destination buffer (Y plane) and the second half to two separate buffers (U and V
 *   planes). It also conditionally fills a buffer with 0xee bytes. The structure strongly
 *   suggests a deinterlacing or color-space conversion routine for image data.
 * @end */
void gui_yuv_bitmap_draw_sw(GuiYuvBitmap *self)

{
  ushort *self_h = (ushort *)self;
  uint8_t reg_13;
  uint8_t *reg_8;
  uint reg_14;
  uint8_t *reg_9;
  uint8_t *reg_10;
  uint8_t *reg_11;
  uint reg_15;
  uint8_t *reg_12;
  int reg_4;
  int reg_1;
  int reg_2;
  uint8_t *reg_5;
  int reg_3;
  uint8_t *reg_6;
  uint32_t *reg_7;
  
  reg_7 = *(uint32_t **)(self_h + 0x12);
  reg_8 = (uint8_t *)*reg_7;
  reg_11 = (uint8_t *)reg_7[1];
  reg_10 = (uint8_t *)reg_7[2];
  reg_15 = (uint)*(ushort *)(reg_7 + 3);
  reg_14 = (uint)*(ushort *)((int)reg_7 + 0xe);
  reg_3 = *(int *)(self_h + 4);
  if ((reg_3 == 0) && (*(int *)(self_h + 6) == 0)) {
    reg_3 = (uint)self_h[10] * (uint)self_h[0xb] + *(int *)(self_h + 2);
    reg_2 = reg_3 + ((int)(uint)self_h[10] >> 1) * ((int)(uint)self_h[0xb] >> 1);
  }
  else {
    reg_2 = *(int *)(self_h + 6);
  }
  reg_12 = (uint8_t *)
           ((uint)self_h[1] * (uint)self_h[10] + *(int *)(self_h + 2) + (uint)*self_h);
  reg_1 = ((int)(uint)self_h[1] >> 1) * ((int)(uint)self_h[10] >> 1);
  reg_4 = (int)(uint)*self_h >> 1;
  reg_6 = (uint8_t *)(reg_3 + reg_1 + reg_4);
  reg_5 = (uint8_t *)(reg_1 + reg_2 + reg_4);
  reg_3 = 0;
  if (reg_14 != 0) {
    do {
      reg_2 = 0;
      reg_9 = reg_12;
      if (reg_15 != 0) {
        do {
          reg_13 = *reg_8;
          reg_8 = reg_8 + 1;
          *reg_9 = reg_13;
          reg_2 = reg_2 + 1;
          reg_9 = reg_9 + 1;
        } while (reg_2 < (int)reg_15);
      }
      reg_12 = reg_12 + self_h[10];
      reg_3 = reg_3 + 1;
    } while (reg_3 < (int)reg_14);
  }
  reg_2 = 0;
  reg_3 = (int)reg_15 >> 1;
  if ((int)reg_14 >> 1 != 0) {
    do {
      reg_1 = 0;
      reg_12 = reg_5;
      reg_8 = reg_6;
      if (reg_3 != 0) {
        do {
          reg_13 = *reg_11;
          reg_11 = reg_11 + 1;
          *reg_8 = reg_13;
          reg_8 = reg_8 + 1;
          *reg_12 = *reg_10;
          reg_12 = reg_12 + 1;
          reg_1 = reg_1 + 1;
          reg_10 = reg_10 + 1;
        } while (reg_1 < reg_3);
      }
      reg_2 = reg_2 + 1;
      reg_6 = reg_6 + ((int)(uint)self_h[10] >> 1);
      reg_5 = reg_5 + ((int)(uint)self_h[10] >> 1);
    } while (reg_2 < (int)reg_14 >> 1);
  }
  if ((*(char *)(self_h + 0xc) != '\0') && (reg_2 = 0, reg_14 != 0)) {
    do {
      reg_1 = 0;
      if (reg_3 != 0) {
        do {
          *reg_8 = 0xee;
          reg_1 = reg_1 + 1;
          reg_8 = reg_8 + 1;
        } while (reg_1 < reg_3);
      }
      reg_2 = reg_2 + 1;
    } while (reg_2 < (int)reg_14);
  }
  return;
}
