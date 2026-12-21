/* ---------------------------------------------------------------------------
 * gui_text_label.c — GuiTextLabel (vtable 0x105b3ee0, 9 methods, Unit 191)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "gui_text_label.h"

/* @k10d gui_text_label_new @ 0x1048ed3c
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105b3ee0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ee0 (vtable 0x105b3ee0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105b3ee0; returns param_1
 * @end */
GuiTextLabel *gui_text_label_new(GuiTextLabel *self)
{
  if ((self != NULL) ||
      (self = (GuiTextLabel *)heap_alloc((void *)0x34), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3ee0/*ROM*/;
    self->color_idx = 0x7;
    self->min_w = 0x0;
    self->h_align = 0x0;
    self->min_h = 0x0;
    self->v_align = 0x0;
    self->str_table = 0x0;
  }
  return self;
}

/* @k10d gui_text_label_delete @ 0x1048ed8e
 * name: verified (structural evidence: stores vtable 0x105b3ee0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3ee0 (vtable 0x105b3ee0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3ee0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_text_label_delete(GuiTextLabel *self, uint flags)
{
  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3ee0/*ROM*/;
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_text_label_draw @ 0x1048edc6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Invokes gui_text_label_render only when the integer at offset 4 of the object is
 *   non-zero.
 * summary:
 *   Checks the 4th field (offset 4) of the object pointed to by param_1. If that field is
 *   non-zero, it calls the single callee gui_text_label_render with no arguments. This
 *   is virtual slot 2 of cls_105b3ee0. No other side effects are visible in the pseudocode.
 * @end */
void gui_text_label_draw(GuiTextLabel *self)
{
  if (self->base.y_plane != 0) {
    gui_text_label_render(self);
  }
  return;
}

/* @k10d gui_text_label_get_bounds @ 0x1048edd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 224 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_text_label_draw 0x1048edc6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_text_label_get_bounds(int out_rect, GuiTextLabel *self)
{
  ushort min_dim;
  int off;
  uint32_t font_eng;
  uint measured;
  void *pt_ptr;
  uint32_t str_ptr;
  uint32_t *rect_ptr;
  int next_off;
  /* stock frame offsets 0x4c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t raw_w;
    uint32_t raw_h;
    uint32_t pt_buf;
    uint32_t copy_buf[5];
    uint32_t sz_w;
    uint32_t rect_words[7];
    uint8_t  tail_[4];
  } frame_;

  off = camera_settings_mgr_get_instance();
  off = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(off + 0x10)), 0xa9);
  str_ptr = *(uint32_t *)((int)self->str_table + off * 4);
  font_eng = get_or_init_static_buffer_103fe528();
  parse_escaped_string_width((int)&frame_.raw_w, (void *)font_eng, (byte *)str_ptr);
  frame_.sz_w = frame_.raw_w;
  frame_.rect_words[0] = frame_.raw_h;
  gui_size_delete((GuiSize *)(void *)&frame_.raw_w, 2);
  min_dim = self->min_w;
  measured = gui_size_get_width((const GuiSize *)(const void *)&frame_.sz_w);
  if (measured <= min_dim) {
    gui_size_set_width((GuiSize *)(void *)&frame_.sz_w, (uint)self->min_w);
  }
  min_dim = self->min_h;
  measured = gui_size_get_height((const GuiSize *)(const void *)&frame_.sz_w);
  if (measured <= min_dim) {
    gui_size_set_height((GuiSize *)(void *)&frame_.sz_w, (uint)self->min_h);
  }
  rect_ptr = frame_.rect_words + 1;
  gui_bounds_new_default((GuiBounds *)(void *)rect_ptr);
  gui_bounds_set_extent((GuiBounds *)(void *)rect_ptr, (const GuiSize *)(const void *)&frame_.sz_w);
  pt_ptr = (void *)gui_point_new((GuiPoint *)(void *)&frame_.pt_buf, (uint)self->base.x, (uint)self->base.y);
  gui_bounds_set_origin((GuiBounds *)(void *)rect_ptr, (const GuiPoint *)(const void *)pt_ptr);
  gui_point_delete((GuiPoint *)(void *)&frame_.pt_buf, 2);
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)((int)frame_.copy_buf + off) = *(uint32_t *)((int)frame_.rect_words + off);
    off = next_off;
  } while (next_off != 0);
  gui_bounds_delete((GuiBounds *)(void *)rect_ptr, 2);
  gui_size_delete((GuiSize *)(void *)&frame_.sz_w, 2);
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)(next_off + out_rect) = *(uint32_t *)((int)frame_.copy_buf + off);
    off = next_off;
  } while (next_off != 0);
  return;
}

/* @k10d gui_text_label_set_text @ 0x1048ef10
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Stores a 16-bit value at offset 0x24 and a 32-bit value at offset 0x30 of the structure
 *   pointed to by param_1.
 * summary:
 *   The function performs two simple memory writes to a caller-provided structure. It
 *   writes param_3 to offset 0x24 and param_2 to offset 0x30. No other side effects or
 *   callees are present.
 * @end */
void gui_text_label_set_text(GuiTextLabel *self, uint32_t str_table, uint16_t color_idx)
{
  self->color_idx = color_idx;
  self->str_table = str_table;
  return;
}

/* @k10d gui_text_label_set_color @ 0x1048ef1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_text_label_set_text 0x1048ef10)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_text_label_set_color(GuiTextLabel *self, uint16_t color_idx)
{
  self->color_idx = color_idx;
  return;
}

/* @k10d gui_text_label_set_h_layout @ 0x1048ef20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_text_label_set_h_layout(GuiTextLabel *self, uint16_t min_w, uint16_t h_align)
{
  self->min_w = min_w;
  self->h_align = h_align;
  return;
}

/* @k10d gui_text_label_set_v_layout @ 0x1048ef2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
void gui_text_label_set_v_layout(GuiTextLabel *self, uint16_t min_h, uint16_t v_align)
{
  self->min_h = min_h;
  self->v_align = v_align;
  return;
}

/* @k10d gui_text_label_render @ 0x1048ef34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Copies a 28-byte block from a local buffer into a structure at param_1 and passes it to
 *   a helper.
 * summary:
 *   The function calls camera_settings_mgr_get_instance and setting_get with ID
 *   0xa9, likely to initialize or validate a setting context. It then copies 28 bytes (7
 *   words) from a local stack buffer (auStack_24) into a region starting at param_1+0x24,
 *   overwriting two 16-bit fields at offsets 0x24 and 0x2c. Finally, it calls
 *   process_event_queue_entry_103fe55a with a value from get_or_init_static_buffer_103fe528
 *   and the local buffer as arguments. The specific camera subsystem is not identifiable
 *   from the available callees.
 * @end */
void gui_text_label_render(GuiTextLabel *self)
{
  int settings_mgr;
  uint32_t lang;
  uint32_t font_eng;
  /* stock builds this record at fp-56 and passes a copy at fp-28 (28 bytes, this field order) */
  struct {
    uint32_t text;
    uint16_t x;
    uint16_t y;
    uint32_t y_plane;
    uint16_t surf_w;
    uint16_t surf_h;
    uint8_t  alpha_en;
    uint8_t  pad19;
    uint16_t min_w;
    uint16_t h_align;
    uint16_t min_h;
    uint16_t v_align;
    uint16_t color_idx;
  } rec, arg;

  settings_mgr = camera_settings_mgr_get_instance();
  lang = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(settings_mgr + 0x10)), 0xa9);
  font_eng = get_or_init_static_buffer_103fe528();
  rec.text = ((uint32_t *)(uintptr_t)self->str_table)[lang];
  rec.x = self->base.x;
  rec.y = self->base.y;
  rec.y_plane = self->base.y_plane;
  rec.surf_w = self->base.surf_w;
  rec.surf_h = self->base.surf_h;
  rec.alpha_en = self->base.alpha_en;
  rec.pad19 = 0;
  rec.min_w = self->min_w;
  rec.h_align = self->h_align;
  rec.min_h = self->min_h;
  rec.v_align = self->v_align;
  rec.color_idx = self->color_idx;
  arg = rec;
  process_event_queue_entry_103fe55a((uint32_t *)font_eng, (uint32_t *)&arg);
  return;
}
