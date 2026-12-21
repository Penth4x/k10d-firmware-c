/* ---------------------------------------------------------------------------
 * gui_bevel_rect.c — GuiBevelRect (vtable 0x105b3e68, 9 methods, Unit 191)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"
#include "gui_bevel_rect.h"

/* @k10d gui_bevel_rect_new @ 0x1048dbc6
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105b3e68; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3e68 (vtable 0x105b3e68, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105b3e68; returns param_1
 * @end */
GuiBevelRect *gui_bevel_rect_new(GuiBevelRect *self)
{
  if ((self != NULL) ||
      (self = (GuiBevelRect *)heap_alloc((void *)0x2c), self != NULL)) {
    gui_filled_rect_new(&self->base);
    self->base.base.vtable = (uint32_t)&DAT_105b3e68/*ROM*/;
  }
  return self;
}

/* @k10d gui_bevel_rect_new_init @ 0x1048dbfc
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105b3e68; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3e68 (vtable 0x105b3e68, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105b3e68; returns param_1
 * @end */
GuiBevelRect *gui_bevel_rect_new_init(GuiBevelRect *self, void *geom_src,
                                      uint32_t x, uint32_t y,
                                      uint32_t unused_5, uint32_t unused_6, uint32_t unused_7,
                                      byte width, byte height)
{
  (void)unused_5;
  (void)unused_6;
  (void)unused_7;
  if ((self != NULL) ||
      (self = (GuiBevelRect *)heap_alloc((void *)0x2c), self != NULL)) {
    gui_filled_rect_new_init(&self->base, geom_src, x, y,
                             (uint16_t)width, (uint16_t)height, 7, 1, 0);
    self->base.base.vtable = (uint32_t)&DAT_105b3e68/*ROM*/;
  }
  return self;
}

/* @k10d gui_bevel_rect_delete @ 0x1048dc64
 * name: verified (structural evidence: stores vtable 0x105b3e68 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3e68 (vtable 0x105b3e68): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3e68 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_bevel_rect_delete(GuiBevelRect *self, uint flags)
{
  if (self != NULL) {
    self->base.base.vtable = (uint32_t)&DAT_105b3e68/*ROM*/;
    gui_filled_rect_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_bevel_rect_draw @ 0x1048dc9c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Checks two masked state fields in a struct and calls one of two handlers based on their
 *   values.
 * summary:
 *   The function reads an int at offset 8 (param_1+2) as a guard; if non-zero it inspects
 *   the low 5 bits of the first ushort and the low 5 bits of the ushort at offset 0x26. If
 *   both are zero (or the first is exactly 4) it calls gui_bevel_rect_draw_hw,
 *   otherwise it calls gui_bevel_rect_draw_sw. It is virtual slot 2 of cls_105b3e68.
 *   The callees are unnamed, so the specific subsystem role is not determinable from this
 *   code alone.
 * @end */
void gui_bevel_rect_draw(GuiBevelRect *self)
{
  uint adj_x;

  if (self->base.base.y_plane != 0) {
    adj_x = (uint)self->base.base.x - 4;
    if (((adj_x & 0x1f) == 0) || (adj_x == 0)) {
      if (((self->base.width - 4) & 0x1f) == 0) {
        gui_bevel_rect_draw_hw(self);
      }
      else {
        gui_bevel_rect_draw_sw(self);
      }
    }
    else {
      gui_bevel_rect_draw_sw(self);
    }
  }
  return;
}

/* @k10d gui_bevel_rect_get_bounds @ 0x1048dcd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_bevel_rect_draw 0x1048dc9c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_bevel_rect_get_bounds(int out_rect, GuiBevelRect *self)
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
  gui_point_set((GuiPoint *)(void *)frame_.pt_obj, self->base.base.x, self->base.base.y);
  frame_.copy_buf[0] = (uint8_t *)0xffffffe8;
  gui_bounds_new_default((GuiBounds *)(void *)frame_.rect_obj);
  gui_bounds_set_origin((GuiBounds *)(void *)frame_.rect_obj, (const GuiPoint *)(const void *)frame_.pt_obj);
  gui_size_new_default((GuiSize *)(void *)frame_.sz_obj);
  gui_size_set((GuiSize *)(void *)frame_.sz_obj, self->base.width, self->base.height);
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

/* @k10d gui_bevel_rect_set_rect @ 0x1048dd9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_bevel_rect_set_rect(GuiBevelRect *self, uint16_t width, uint16_t height, uint16_t color_idx)
{
  self->base.color_idx = color_idx;
  self->base.width = width;
  self->base.height = height;
  return;
}

/* @k10d gui_bevel_rect_draw_hw @ 0x1048ddac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_bevel_rect_draw_hw(GuiBevelRect *self)

{
  ushort *self_h = (ushort *)self;
  int reg_14;
  ushort reg_19;
  ushort reg_20;
  ushort reg_21;
  ushort reg_22;
  byte reg_7;
  byte reg_8;
  byte reg_9;
  byte reg_10;
  byte reg_2;
  byte reg_3;
  byte reg_4;
  byte reg_5;
  byte reg_6;
  int reg_15;
  int reg_16;
  int reg_17;
  uint16_t *reg_18;
  /* stock frame offsets 0x50..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t reg_1[2];
    uint8_t pad_0_[16];
    int reg_13;
    int reg_12;
    uint8_t pad_1_[4];
    int reg_11;
    uint8_t tail_[32];
  } frame_;
  reg_18 = (uint16_t *)frame_.reg_1;
  reg_16 = osd_blitter_get_sensor();
  reg_6 = bRam1059852f;
  reg_5 = bRam1059852e;
  reg_4 = bRam1059852d;
  reg_3 = bRam1059852c;
  reg_2 = bRam1059852b;
  reg_10 = bRam1059852a;
  reg_9 = bRam10598529;
  reg_8 = bRam10598528;
  reg_7 = bRam10598527;
  reg_17 = *(int *)(reg_16 + 4);
  reg_16 = *(int *)(self_h + 2);
  frame_.reg_12 = *(int *)(self_h + 4);
  if ((frame_.reg_12 == 0) && (*(int *)(self_h + 6) == 0)) {
    frame_.reg_11 = ((int)(uint)self_h[10] >> 1) * ((int)(uint)self_h[0xb] >> 1);
    frame_.reg_12 = (uint)self_h[10] * (uint)self_h[0xb] + reg_16;
    frame_.reg_13 = frame_.reg_12 + frame_.reg_11;
    frame_.reg_11 = frame_.reg_11 + frame_.reg_13;
  }
  else {
    frame_.reg_13 = *(int *)(self_h + 6);
    frame_.reg_11 = *(int *)(self_h + 8);
  }
  reg_20 = self_h[1];
  reg_21 = self_h[10];
  reg_14 = ((int)(uint)reg_20 >> 1) * ((int)(uint)reg_21 >> 1);
  reg_22 = self_h[0x13];
  reg_19 = *self_h;
  reg_18[1] = self_h[0x14];
  reg_15 = (int)(uint)reg_19 >> 1;
  reg_18[3] = reg_21;
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),(uint)reg_20 * (uint)reg_21 + reg_16 + (uint)reg_19,(ushort)reg_4,reg_22,
               reg_18[1],reg_18[3]);
  reg_19 = self_h[0x13];
  reg_20 = self_h[10];
  ((int16_t *)reg_18)[1] = (short)((int)(uint)self_h[0x14] >> 1);
  ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_20 >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),reg_14 + frame_.reg_12 + reg_15,(ushort)reg_6,(short)((int)(uint)reg_19 >> 1),
               reg_18[1],reg_18[3]);
  reg_19 = self_h[0x13];
  reg_20 = self_h[10];
  ((int16_t *)reg_18)[1] = (short)((int)(uint)self_h[0x14] >> 1);
  ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_20 >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),reg_14 + frame_.reg_13 + reg_15,(ushort)reg_5,(short)((int)(uint)reg_19 >> 1),
               reg_18[1],reg_18[3]);
  reg_20 = self_h[1];
  reg_21 = self_h[10];
  reg_14 = ((int)(uint)reg_20 >> 1) * ((int)(uint)reg_21 >> 1);
  reg_22 = self_h[0x13];
  reg_19 = *self_h;
  reg_18[1] = self_h[0x14] - 4;
  reg_15 = (int)(uint)reg_19 >> 1;
  reg_18[3] = reg_21;
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),(uint)reg_20 * (uint)reg_21 + reg_16 + (uint)reg_19,(ushort)reg_7,reg_22 - 4,
               reg_18[1],reg_18[3]);
  reg_19 = self_h[0x13];
  reg_20 = self_h[10];
  ((int16_t *)reg_18)[1] = (short)((int)(self_h[0x14] - 4) >> 1);
  ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_20 >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),reg_14 + frame_.reg_12 + reg_15,(ushort)reg_9,(short)((int)(reg_19 - 4) >> 1),
               reg_18[1],reg_18[3]);
  reg_19 = self_h[0x13];
  reg_20 = self_h[10];
  ((int16_t *)reg_18)[1] = (short)((int)(self_h[0x14] - 4) >> 1);
  ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_20 >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),reg_14 + frame_.reg_13 + reg_15,(ushort)reg_8,(short)((int)(reg_19 - 4) >> 1),
               reg_18[1],reg_18[3]);
  reg_20 = self_h[1];
  reg_21 = self_h[10];
  reg_19 = *self_h;
  reg_14 = ((int)(reg_20 + 4) >> 1) * ((int)(uint)reg_21 >> 1);
  reg_22 = self_h[0x13];
  reg_18[1] = self_h[0x14] - 8;
  reg_15 = (int)(reg_19 + 4) >> 1;
  reg_18[3] = reg_21;
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),(reg_20 + 4) * (uint)reg_21 + 4 + reg_16 + (uint)reg_19,(ushort)reg_10,reg_22 - 8,
               reg_18[1],reg_18[3]);
  reg_19 = self_h[0x13];
  reg_20 = self_h[10];
  ((int16_t *)reg_18)[1] = (short)((int)(self_h[0x14] - 8) >> 1);
  ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_20 >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),frame_.reg_12 + reg_14 + reg_15,(ushort)reg_3,(short)((int)(reg_19 - 8) >> 1),
               reg_18[1],reg_18[3]);
  reg_19 = self_h[0x13];
  reg_20 = self_h[10];
  ((int16_t *)reg_18)[1] = (short)((int)(self_h[0x14] - 8) >> 1);
  ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_20 >> 1);
  osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),reg_14 + frame_.reg_13 + reg_15,(ushort)reg_2,(short)((int)(reg_19 - 8) >> 1),
               reg_18[1],reg_18[3]);
  if (*(char *)(self_h + 0xc) != '\0') {
    reg_20 = self_h[1];
    reg_21 = self_h[10];
    reg_22 = self_h[0x13];
    reg_19 = *self_h;
    reg_18[1] = self_h[0x14];
    ((int16_t *)reg_18)[3] = (short)((int)(uint)reg_21 >> 1);
    osd_display_driver_fill_rect((OsdDisplayDriver *)(uintptr_t)(reg_17),(uint)reg_20 * ((int)(uint)reg_21 >> 1) + frame_.reg_11 + ((int)(uint)reg_19 >> 1),
                 0xee,(short)((int)(uint)reg_22 >> 1),reg_18[1],
                 reg_18[3]);
  }
  return;
}

/* @k10d gui_bevel_rect_draw_sw @ 0x1048e088
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Sets up multiple rectangular regions for the image sensor metering system using a
 *   region configuration helper.
 * summary:
 *   The function calculates offsets and dimensions for up to nine rectangular regions based
 *   on a structure passed in param_1. It calls gui_bevel_rect_fill_plane
 *   repeatedly, passing calculated pointers, dimensions, and specific region IDs (stored in
 *   uRam1059852x globals) to define these areas. The logic includes conditional handling
 *   for a flag at param_1+0xc and arithmetic involving offsets of 4 and 8, suggesting a
 *   grid-based or multi-zone metering layout.
 * @end */
void gui_bevel_rect_draw_sw(GuiBevelRect *self)

{
  ushort *self_h = (ushort *)self;
  int reg_4;
  ushort reg_13;
  ushort reg_14;
  ushort reg_15;
  ushort reg_16;
  uint8_t reg_17;
  uint8_t reg_18;
  uint8_t reg_19;
  uint8_t reg_20;
  uint8_t reg_9;
  uint8_t reg_10;
  uint8_t reg_11;
  uint8_t reg_12;
  int reg_5;
  int reg_6;
  int reg_7;
  uint16_t *reg_8;
  uint32_t reg_1[2];   /* grown: written through an alias up to +8 */
  int reg_3;
  int reg_2;
  
  reg_12 = uRam1059852f;
  reg_11 = uRam1059852e;
  reg_10 = uRam1059852c;
  reg_9 = uRam1059852b;
  reg_20 = uRam1059852a;
  reg_19 = uRam10598529;
  reg_18 = uRam10598528;
  reg_17 = uRam10598527;
  reg_8 = (uint16_t *)reg_1;
  reg_5 = *(int *)(self_h + 2);
  reg_7 = *(int *)(self_h + 4);
  if ((reg_7 == 0) && (*(int *)(self_h + 6) == 0)) {
    reg_7 = (uint)self_h[10] * (uint)self_h[0xb] + reg_5;
    reg_2 = ((int)(uint)self_h[10] >> 1) * ((int)(uint)self_h[0xb] >> 1);
    reg_3 = reg_7 + reg_2;
    reg_2 = reg_2 + reg_3;
  }
  else {
    reg_3 = *(int *)(self_h + 6);
    reg_2 = *(int *)(self_h + 8);
  }
  reg_13 = self_h[10];
  reg_4 = ((int)(uint)self_h[1] >> 1) * ((int)(uint)reg_13 >> 1);
  reg_6 = (int)(uint)*self_h >> 1;
  gui_bevel_rect_fill_plane(self,(uint8_t *)((uint)self_h[1] * (uint)reg_13 + reg_5 + (uint)*self_h),
               uRam1059852d,(uint)self_h[0x13],self_h[0x14],reg_13);
  reg_13 = self_h[0x13];
  reg_14 = self_h[10];
  ((int16_t *)reg_8)[1] = (short)((int)(uint)self_h[0x14] >> 1);
  ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_14 >> 1);
  gui_bevel_rect_fill_plane(self,(uint8_t *)(reg_4 + reg_7 + reg_6),reg_12,(int)(uint)reg_13 >> 1,
               reg_8[1],reg_8[3]);
  reg_13 = self_h[0x13];
  reg_14 = self_h[10];
  ((int16_t *)reg_8)[1] = (short)((int)(uint)self_h[0x14] >> 1);
  ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_14 >> 1);
  gui_bevel_rect_fill_plane(self,(uint8_t *)(reg_4 + reg_3 + reg_6),reg_11,(int)(uint)reg_13 >> 1,
               reg_8[1],reg_8[3]);
  reg_14 = self_h[1];
  reg_15 = self_h[10];
  reg_4 = ((int)(uint)reg_14 >> 1) * ((int)(uint)reg_15 >> 1);
  reg_16 = self_h[0x13];
  reg_13 = *self_h;
  reg_8[1] = self_h[0x14] - 4;
  reg_6 = (int)(uint)reg_13 >> 1;
  reg_8[3] = reg_15;
  gui_bevel_rect_fill_plane(self,(uint8_t *)((uint)reg_14 * (uint)reg_15 + reg_5 + (uint)reg_13),reg_17,
               (uint)(ushort)(reg_16 - 4),reg_8[1],reg_8[3]);
  reg_13 = self_h[0x13];
  reg_14 = self_h[10];
  ((int16_t *)reg_8)[1] = (short)((int)(self_h[0x14] - 4) >> 1);
  ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_14 >> 1);
  gui_bevel_rect_fill_plane(self,(uint8_t *)(reg_4 + reg_7 + reg_6),reg_19,(int)(reg_13 - 4) >> 1 & 0xffff,
               reg_8[1],reg_8[3]);
  reg_13 = self_h[0x13];
  reg_14 = self_h[10];
  ((int16_t *)reg_8)[1] = (short)((int)(self_h[0x14] - 4) >> 1);
  ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_14 >> 1);
  gui_bevel_rect_fill_plane(self,(uint8_t *)(reg_4 + reg_3 + reg_6),reg_18,
               (int)(reg_13 - 4) >> 1 & 0xffff,reg_8[1],reg_8[3]);
  reg_14 = self_h[1];
  reg_15 = self_h[10];
  reg_13 = *self_h;
  reg_4 = ((int)(reg_14 + 4) >> 1) * ((int)(uint)reg_15 >> 1);
  reg_16 = self_h[0x13];
  reg_8[1] = self_h[0x14] - 8;
  reg_6 = (int)(reg_13 + 4) >> 1;
  reg_8[3] = reg_15;
  gui_bevel_rect_fill_plane(self,(uint8_t *)((reg_14 + 4) * (uint)reg_15 + 4 + reg_5 + (uint)reg_13),reg_20,
               (uint)(ushort)(reg_16 - 8),reg_8[1],reg_8[3]);
  reg_13 = self_h[0x13];
  reg_14 = self_h[10];
  ((int16_t *)reg_8)[1] = (short)((int)(self_h[0x14] - 8) >> 1);
  ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_14 >> 1);
  gui_bevel_rect_fill_plane(self,(uint8_t *)(reg_7 + reg_4 + reg_6),reg_10,(int)(reg_13 - 8) >> 1 & 0xffff
               ,reg_8[1],reg_8[3]);
  reg_13 = self_h[0x13];
  reg_14 = self_h[10];
  ((int16_t *)reg_8)[1] = (short)((int)(self_h[0x14] - 8) >> 1);
  ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_14 >> 1);
  gui_bevel_rect_fill_plane(self,(uint8_t *)(reg_4 + reg_3 + reg_6),reg_9,
               (int)(reg_13 - 8) >> 1 & 0xffff,reg_8[1],reg_8[3]);
  if (*(char *)(self_h + 0xc) != '\0') {
    reg_14 = self_h[1];
    reg_15 = self_h[10];
    reg_16 = self_h[0x13];
    reg_13 = *self_h;
    reg_8[1] = self_h[0x14];
    ((int16_t *)reg_8)[3] = (short)((int)(uint)reg_15 >> 1);
    gui_bevel_rect_fill_plane(self,(uint8_t *)
                         ((uint)reg_14 * ((int)(uint)reg_15 >> 1) + reg_2 +
                         ((int)(uint)reg_13 >> 1)),0xee,(int)(uint)reg_16 >> 1,
                 reg_8[1],reg_8[3]);
  }
  return;
}

/* @k10d gui_bevel_rect_fill_plane @ 0x1048e314
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_bevel_rect_fill_plane(GuiBevelRect *self, uint8_t *dst, uint8_t val,
                               int width, ushort height, ushort stride)
{
  uint8_t *row_p;
  int col;
  int row;

  (void)self;
  row = 0;
  if (height != 0) {
    do {
      col = 0;
      row_p = dst;
      if (0 < width) {
        do {
          *row_p = val;
          col = col + 1;
          row_p = row_p + 1;
        } while (col < width);
      }
      row = row + 1;
      dst = dst + stride;
    } while (row < (int)(uint)height);
  }
  return;
}
