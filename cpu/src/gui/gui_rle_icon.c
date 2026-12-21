/* ---------------------------------------------------------------------------
 * gui_rle_icon.c — GuiRleIcon (vtable 0x105b3ea0, 9 methods, Unit 191)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_rle_icon.h"

/* @k10d gui_rle_icon_new @ 0x1048e340
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b3ea0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ea0 (vtable 0x105b3ea0, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b3ea0; returns param_1
 * @end */
GuiRleIcon *gui_rle_icon_new(GuiRleIcon *self)
{
  if ((self != NULL) ||
      (self = (GuiRleIcon *)heap_alloc((void *)0x28), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3ea0/*ROM*/;
    self->icon_id = 0;
  }
  return self;
}

/* @k10d gui_rle_icon_new_init @ 0x1048e37c
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b3ea0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ea0 (vtable 0x105b3ea0, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b3ea0; returns param_1
 * @end */
GuiRleIcon *gui_rle_icon_new_init(GuiRleIcon *self, void *geom_src,
                                  uint32_t x, uint32_t y, uint16_t icon_id,
                                  uint8_t alpha_en, uint8_t dirty)
{
  if ((self != NULL) ||
      (self = (GuiRleIcon *)heap_alloc((void *)0x28), self != NULL)) {
    gui_drawable_new_init(&self->base, (int)(uintptr_t)geom_src, x, y, alpha_en, dirty);
    self->base.vtable = (uint32_t)&DAT_105b3ea0/*ROM*/;
    self->icon_id = icon_id;
  }
  return self;
}

/* @k10d gui_rle_icon_delete @ 0x1048e3d8
 * name: verified (structural evidence: stores vtable 0x105b3ea0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3ea0 (vtable 0x105b3ea0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3ea0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_rle_icon_delete(GuiRleIcon *self, uint flags)
{
  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3ea0/*ROM*/;
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_rle_icon_draw @ 0x1048e410
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Checks a pointer field and a flag byte to call one of two helper functions.
 * summary:
 *   The function reads an integer at offset 4 of the object; if non-zero, it checks a byte
 *   at offset 0x18. If the byte is zero, it calls gui_rle_icon_draw_opaque; otherwise, it
 *   calls gui_rle_icon_draw_alpha. The callees are not yet named, so the specific
 *   subsystem behavior is unknown.
 * @end */
void gui_rle_icon_draw(GuiRleIcon *self)
{
  if (self->base.y_plane != 0) {
    if (self->base.alpha_en == 0) {
      gui_rle_icon_draw_opaque(self);
    }
    else {
      gui_rle_icon_draw_alpha(self);
    }
  }
  return;
}

/* @k10d gui_rle_icon_get_bounds @ 0x1048e42e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 210 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_rle_icon_draw 0x1048e410)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_rle_icon_get_bounds(int out_rect, GuiRleIcon *self)
{
  /* stock 0x1048e42e, frame: pt = r14-32 (pair), rect = r14-24 (4-word widget), sz = r14-8 (pair),
     snap = r14-48 (snapshot of rect). The result is rect as it stands after both copies, returned through
     out_rect (16 bytes); it is snapshotted before the temporaries are released. */
  uint32_t pt[2];
  uint32_t rect[4];
  uint32_t sz[2];
  uint32_t snap[4];
  short *entry;
  int idx;

  gui_point_new_default((GuiPoint *)(void *)pt);
  gui_point_set((GuiPoint *)(void *)pt, (uint32_t)self->base.x, (uint32_t)self->base.y);
  gui_bounds_new_default((GuiBounds *)(void *)rect);
  gui_bounds_set_origin((GuiBounds *)(void *)rect, (const GuiPoint *)(const void *)pt);
  entry = gui_rle_icon_lookup_entry(self);
  gui_size_new_default((GuiSize *)(void *)sz);
  gui_size_set((GuiSize *)(void *)sz, (uint32_t)*(uint16_t *)((int)entry + 0x14), (uint32_t)*(uint16_t *)((int)entry + 0x16));
  gui_bounds_set_extent((GuiBounds *)(void *)rect, (const GuiSize *)(const void *)sz);
  for (idx = 3; idx >= 0; idx--) snap[idx] = rect[idx];
  gui_size_delete((GuiSize *)(void *)sz, 2);
  gui_bounds_delete((GuiBounds *)(void *)rect, 2);
  gui_point_delete((GuiPoint *)(void *)pt, 2);
  for (idx = 3; idx >= 0; idx--) ((uint32_t *)out_rect)[idx] = snap[idx];
  return;
}

/* @k10d gui_rle_icon_set_id @ 0x1048e500
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to offset 0x24 of a structure pointed to by param_1.
 * summary:
 *   The function stores param_2 into the memory location at param_1 + 0x24. It has no
 *   callees and performs no other operations. The specific role of the structure or the
 *   field at offset 0x24 cannot be determined from the provided pseudocode and caller
 *   context.
 * @end */
void gui_rle_icon_set_id(GuiRleIcon *self, uint16_t icon_id)
{
  self->icon_id = icon_id;
  return;
}

/* @k10d gui_rle_icon_lookup_entry @ 0x1048e506
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Linearly searches a fixed-size table of short values for a match against a value at
 *   param_1+0x24.
 * summary:
 *   Iterates through a table starting at 0x10225f4c with a stride of 0xe bytes, comparing
 *   each entry to the short value at offset 0x24 of param_1. The loop terminates when the
 *   sentinel value stored at 0x10100000 is encountered. Returns the pointer to the matching
 *   entry if found, otherwise returns the base pointer 0x10225f30. No callees are invoked.
 * @end */
short *gui_rle_icon_lookup_entry(GuiRleIcon *self)
{
  short *entry;
  short cur_id;

  entry = (short *)0x10225f4c/*ROM*/;
  if (sRam10225f4c != sRam10100000) {
    cur_id = sRam10225f4c;
    do {
      if (cur_id == (short)self->icon_id) {
        return entry;
      }
      entry = entry + 0xe;
      cur_id = *entry;
    } while (cur_id != sRam10100000);
  }
  return (short *)0x10225f30/*ROM*/;
}

/* @k10d gui_rle_icon_draw_alpha @ 0x1048e538
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_rle_icon_draw_alpha(GuiRleIcon *self)

{
  ushort *self_h = (ushort *)self;
  int reg_4;
  ushort reg_27;
  char reg_2;
  uint reg_28;
  byte reg_1;
  int reg_9;
  int reg_10;
  char *reg_22;
  int reg_11;
  char *reg_18;
  byte *reg_13;
  int reg_5;
  uint reg_23;
  uint reg_24;
  uint reg_25;
  byte *reg_14;
  int reg_6;
  uint reg_26;
  int reg_7;
  char *reg_19;
  int reg_8;
  char *reg_20;
  char *reg_21;
  char *reg_17;
  byte *reg_12;
  char *reg_16;
  char *reg_15;
  int reg_3;
  
  reg_5 = (uintptr_t)(gui_rle_icon_lookup_entry(self));
  reg_28 = (uint)*(ushort *)(reg_5 + 0x14);
  reg_27 = *(ushort *)(reg_5 + 0x16);
  reg_7 = *(int *)(reg_5 + 0x10);
  reg_6 = *(int *)(self_h + 4);
  if ((reg_6 == 0) && (*(int *)(self_h + 6) == 0)) {
    reg_6 = (uint)self_h[10] * (uint)self_h[0xb] + *(int *)(self_h + 2);
    reg_8 = ((int)(uint)self_h[10] >> 1) * ((int)(uint)self_h[0xb] >> 1);
    reg_11 = reg_6 + reg_8;
    reg_8 = reg_8 + reg_11;
  }
  else {
    reg_11 = *(int *)(self_h + 6);
    reg_8 = *(int *)(self_h + 8);
  }
  reg_24 = (uint)self_h[1];
  reg_10 = (int)(uint)self_h[10] >> 1;
  reg_4 = ((int)reg_24 >> 1) * reg_10;
  reg_17 = (char *)(reg_24 * self_h[10] + *(int *)(self_h + 2) + (uint)*self_h);
  reg_9 = (int)(uint)*self_h >> 1;
  reg_16 = (char *)(reg_4 + reg_11 + reg_9);
  reg_15 = (char *)(reg_6 + reg_4 + reg_9);
  reg_12 = (byte *)(reg_24 * reg_10 + reg_8 + reg_9);
  reg_20 = (char *)(*(int *)(reg_5 + 4) +
                    *(int *)(reg_7 + (uint)*(ushort *)(reg_5 + 0x18) * 0xc));
  reg_6 = (uint)*(ushort *)(reg_5 + 0x18) * 3;
  reg_19 = (char *)(*(int *)(reg_5 + 8) + *(int *)((reg_6 + 1) * 4 + reg_7));
  reg_21 = (char *)(*(int *)(reg_5 + 0xc) + *(int *)(reg_7 + (reg_6 + 2) * 4));
  reg_3 = 0;
  if (reg_27 != 0) {
    reg_24 = (int)reg_28 >> 1;
    do {
      reg_26 = 0;
      reg_18 = reg_17 + self_h[10];
      reg_25 = 0;
      reg_22 = reg_17;
      if (reg_28 != 0) {
        do {
          reg_2 = *reg_20;
          reg_26 = reg_26 + 1 & 0xffff;
          reg_23 = (uint)(byte)reg_20[1];
          if (reg_28 < 0x100) {
            reg_20 = reg_20 + 2;
            reg_26 = reg_26 + 1;
          }
          else {
            reg_23 = (uint)CONCAT11(reg_20[1],reg_20[2]);
            reg_20 = reg_20 + 3;
            reg_26 = reg_26 + 2;
          }
          reg_26 = reg_26 & 0xffff;
          reg_5 = 0;
          if (reg_23 != 0) {
            do {
              *reg_22 = reg_2;
              *reg_18 = reg_2;
              reg_18 = reg_18 + 1;
              reg_5 = reg_5 + 1;
              reg_22 = reg_22 + 1;
            } while (reg_5 < (int)reg_23);
          }
          reg_25 = reg_25 + reg_23 & 0xffff;
        } while (reg_25 < reg_28);
      }
      reg_13 = reg_12 + ((int)(uint)self_h[10] >> 1);
      reg_5 = 0;
      reg_22 = reg_17;
      reg_14 = reg_12;
      if (reg_24 != 0) {
        do {
          reg_18 = reg_22 + 1;
          if (*reg_22 == 'i') {
            reg_1 = 0;
          }
          else {
            reg_1 = 0xe0;
          }
          reg_22 = reg_22 + 2;
          if (*reg_18 != 'i') {
            reg_1 = reg_1 | 0xe;
          }
          *reg_14 = reg_1;
          *reg_13 = reg_1;
          reg_13 = reg_13 + 1;
          reg_5 = reg_5 + 1;
          reg_14 = reg_14 + 1;
        } while (reg_5 < (int)reg_24);
      }
      reg_20 = reg_20 + reg_26;
      reg_17 = reg_17 + (uint)self_h[10] * 2;
      reg_12 = reg_12 + self_h[10];
      reg_25 = 0;
      reg_22 = reg_15;
      if (reg_24 != 0) {
        do {
          reg_2 = *reg_19;
          reg_26 = (uint)(byte)reg_19[1];
          if (reg_24 < 0x100) {
            reg_19 = reg_19 + 2;
          }
          else {
            reg_26 = (uint)CONCAT11(reg_19[1],reg_19[2]);
            reg_19 = reg_19 + 3;
          }
          if (reg_2 == 0xd4) {
            reg_22 = reg_22 + reg_26;
          }
          else {
            reg_5 = 0;
            if (reg_26 != 0) {
              do {
                *reg_22 = reg_2;
                reg_5 = reg_5 + 1;
                reg_22 = reg_22 + 1;
              } while (reg_5 < (int)reg_26);
            }
          }
          reg_25 = reg_25 + reg_26 & 0xffff;
        } while (reg_25 < reg_24);
      }
      reg_15 = reg_15 + ((int)(uint)self_h[10] >> 1);
      reg_25 = 0;
      reg_22 = reg_16;
      if (reg_24 != 0) {
        do {
          reg_2 = *reg_21;
          reg_26 = (uint)(byte)reg_21[1];
          if (reg_24 < 0x100) {
            reg_21 = reg_21 + 2;
          }
          else {
            reg_26 = (uint)CONCAT11(reg_21[1],reg_21[2]);
            reg_21 = reg_21 + 3;
          }
          if (reg_2 == 0xea) {
            reg_22 = reg_22 + reg_26;
          }
          else {
            reg_5 = 0;
            if (reg_26 != 0) {
              do {
                *reg_22 = reg_2;
                reg_5 = reg_5 + 1;
                reg_22 = reg_22 + 1;
              } while (reg_5 < (int)reg_26);
            }
          }
          reg_25 = reg_25 + reg_26 & 0xffff;
        } while (reg_25 < reg_24);
      }
      reg_16 = reg_16 + ((int)(uint)self_h[10] >> 1);
      reg_3 = reg_3 + 2;
    } while (reg_3 < (int)(uint)reg_27);
  }
  return;
}

/* @k10d gui_rle_icon_draw_opaque @ 0x1048e7b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Decodes a run-length encoded (RLE) stream into a 2D buffer using a palette/lookup
 *   table.
 * summary:
 *   The function iterates through rows of a destination buffer defined by param_1 (width,
 *   height, stride). It reads encoded tokens from three separate source streams (pointed to
 *   by offsets in the object returned by gui_rle_icon_lookup_entry). Each token consists
 *   of a value and a length; if the value matches a specific skip code ('i', 0xd4, 0xea),
 *   the destination pointer is advanced without writing, otherwise the value is repeated
 *   for the specified length. This is a standard RLE decompression routine, likely for a
 *   small UI graphic or icon given the byte-level operations and specific skip markers.
 * @end */
/* WARNING: Instruction at (ram,0x1048e888) overlaps instruction at (ram,0x1048e886)
    */

void gui_rle_icon_draw_opaque(GuiRleIcon *self)

{
  ushort *self_h = (ushort *)self;
  int reg_3;
  ushort reg_19;
  char reg_1;
  uint reg_20;
  uint reg_21;
  uint reg_22;
  int reg_8;
  char *reg_15;
  char *reg_16;
  int reg_4;
  int reg_5;
  uint reg_17;
  int reg_6;
  uint reg_18;
  char *reg_11;
  int reg_7;
  char *reg_12;
  char *reg_13;
  char *reg_14;
  char *reg_10;
  char *reg_9;
  int reg_2;
  
  reg_4 = (uintptr_t)(gui_rle_icon_lookup_entry(self));
  reg_20 = (uint)*(ushort *)(reg_4 + 0x14);
  reg_19 = *(ushort *)(reg_4 + 0x16);
  reg_5 = *(int *)(reg_4 + 0x10);
  reg_6 = *(int *)(self_h + 4);
  if ((reg_6 == 0) && (*(int *)(self_h + 6) == 0)) {
    reg_6 = (uint)self_h[10] * (uint)self_h[0xb] + *(int *)(self_h + 2);
    reg_7 = ((int)(uint)self_h[10] >> 1) * ((int)(uint)self_h[0xb] >> 1) + reg_6;
  }
  else {
    reg_7 = *(int *)(self_h + 6);
  }
  reg_14 = (char *)((uint)self_h[1] * (uint)self_h[10] + *(int *)(self_h + 2) + (uint)*self_h);
  reg_3 = ((int)(uint)self_h[1] >> 1) * ((int)(uint)self_h[10] >> 1);
  reg_8 = (int)(uint)*self_h >> 1;
  reg_9 = (char *)(reg_6 + reg_3 + reg_8);
  reg_10 = (char *)(reg_3 + reg_7 + reg_8);
  reg_13 = (char *)(*(int *)(reg_4 + 4) +
                    *(int *)(reg_5 + (uint)*(ushort *)(reg_4 + 0x18) * 0xc));
  reg_6 = (uint)*(ushort *)(reg_4 + 0x18) * 3;
  reg_12 = (char *)(*(int *)(reg_4 + 8) + *(int *)((reg_6 + 1) * 4 + reg_5));
  reg_2 = 0;
  reg_11 = (char *)(*(int *)(reg_4 + 0xc) + *(int *)(reg_5 + (reg_6 + 2) * 4));
  if (reg_19 != 0) {
    reg_21 = (int)reg_20 >> 1;
    do {
      reg_18 = 0;
      reg_17 = 0;
      reg_15 = reg_14 + self_h[10];
      reg_16 = reg_14;
      if (reg_20 != 0) {
        do {
          reg_1 = *reg_13;
          reg_18 = reg_18 + 1 & 0xffff;
          reg_22 = (uint)(byte)reg_13[1];
          if (reg_20 < 0x100) {
            reg_13 = reg_13 + 2;
            reg_18 = reg_18 + 1;
          }
          else {
            reg_22 = (uint)CONCAT11(reg_13[1],reg_13[2]);
            reg_13 = reg_13 + 3;
            reg_18 = reg_18 + 2;
          }
          reg_18 = reg_18 & 0xffff;
          if (reg_1 == 'i') {
            reg_16 = reg_16 + reg_22;
            reg_15 = reg_15 + reg_22;
          }
          else {
            reg_4 = 0;
            if (reg_22 != 0) {
              do {
                *reg_16 = reg_1;
                *reg_15 = reg_1;
                reg_15 = reg_15 + 1;
                reg_4 = reg_4 + 1;
                reg_16 = reg_16 + 1;
              } while (reg_4 < (int)reg_22);
            }
          }
          reg_17 = reg_17 + reg_22 & 0xffff;
        } while (reg_17 < reg_20);
      }
      reg_13 = reg_13 + reg_18;
      reg_14 = reg_14 + (uint)self_h[10] * 2;
      reg_17 = 0;
      reg_16 = reg_9;
      if (reg_21 != 0) {
        do {
          reg_1 = *reg_12;
          reg_18 = (uint)(byte)reg_12[1];
          if (reg_21 < 0x100) {
            reg_12 = reg_12 + 2;
          }
          else {
            reg_18 = (uint)CONCAT11(reg_12[1],reg_12[2]);
            reg_12 = reg_12 + 3;
          }
          if (reg_1 == 0xd4) {
            reg_16 = reg_16 + reg_18;
          }
          else {
            reg_4 = 0;
            if (reg_18 != 0) {
              do {
                *reg_16 = reg_1;
                reg_4 = reg_4 + 1;
                reg_16 = reg_16 + 1;
              } while (reg_4 < (int)reg_18);
            }
          }
          reg_17 = reg_17 + reg_18 & 0xffff;
        } while (reg_17 < reg_21);
      }
      reg_9 = reg_9 + ((int)(uint)self_h[10] >> 1);
      reg_17 = 0;
      reg_16 = reg_10;
      if (reg_21 != 0) {
        do {
          reg_1 = *reg_11;
          reg_18 = (uint)(byte)reg_11[1];
          if (reg_21 < 0x100) {
            reg_11 = reg_11 + 2;
          }
          else {
            reg_18 = (uint)CONCAT11(reg_11[1],reg_11[2]);
            reg_11 = reg_11 + 3;
          }
          if (reg_1 == 0xea) {
            reg_16 = reg_16 + reg_18;
          }
          else {
            reg_4 = 0;
            if (reg_18 != 0) {
              do {
                *reg_16 = reg_1;
                reg_4 = reg_4 + 1;
                reg_16 = reg_16 + 1;
              } while (reg_4 < (int)reg_18);
            }
          }
          reg_17 = reg_17 + reg_18 & 0xffff;
        } while (reg_17 < reg_21);
      }
      reg_10 = reg_10 + ((int)(uint)self_h[10] >> 1);
      reg_2 = reg_2 + 2;
    } while (reg_2 < (int)(uint)reg_19);
  }
  return;
}
