/* ---------------------------------------------------------------------------
 * gui_numeric_label.c — GuiNumericLabel (vtable 0x105b3f00, 8 methods, Units 191+192)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_numeric_label.h"

/* @k10d gui_numeric_label_new @ 0x1048efd2
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b3f00; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3f00 (vtable 0x105b3f00, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b3f00; returns param_1
 * @end */
GuiNumericLabel *gui_numeric_label_new(GuiNumericLabel *self)
{
  if ((self != NULL) ||
      (self = (GuiNumericLabel *)heap_alloc((void *)0x30), self != NULL)) {
    gui_drawable_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105b3f00/*ROM*/;
    self->value = 0;
    self->digits = 5;
    self->pad_mode = 0;
    self->color_idx = 7;
    self->min_w = 0;
    self->h_align = 0;
  }
  return self;
}

/* @k10d gui_numeric_label_delete @ 0x1048f028
 * name: verified (structural evidence: stores vtable 0x105b3f00 to *this; heap_free(this) under (param_2 & 1))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3f00 (vtable 0x105b3f00): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3f00 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_numeric_label_delete(GuiNumericLabel *self, uint flags)
{
  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105b3f00/*ROM*/;
    gui_drawable_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_numeric_label_draw @ 0x1048f060
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Invokes gui_numeric_label_render when the object's 4-byte field at offset 4 is
 *   non-zero.
 * summary:
 *   Checks the int at param_1+4; if it is not zero, calls the single callee
 *   gui_numeric_label_render with no arguments. It is virtual slot 2 of
 *   cls_105b3f00. No other side effects are visible in the pseudocode.
 * @end */
void gui_numeric_label_draw(GuiNumericLabel *self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
  if (self->base.y_plane != 0) {
    gui_numeric_label_render(self, arg2, arg3, (void *)(uintptr_t)arg4);
  }
  return;
}

/* @k10d gui_numeric_label_get_bounds @ 0x1048f070
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_numeric_label_draw 0x1048f060)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_numeric_label_get_bounds(int out_rect, GuiNumericLabel *self)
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
  gui_size_set((GuiSize *)(void *)frame_.sz_obj, 0x78, 0x30);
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

/* @k10d gui_numeric_label_set_value @ 0x1048f138
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Writes a 4-byte record (two bytes from a pointer, two individual bytes) into a struct
 *   at fixed offsets.
 * summary:
 *   The function stores the value pointed to by param_2 into param_1+0x24, param_3 into
 *   param_1+0x26, and param_4 into param_1+0x27. It performs no other operations and has no
 *   callees. The specific meaning of the fields or the struct is not determinable from the
 *   code alone.
 * @end */
void gui_numeric_label_set_value(GuiNumericLabel *self, uint16_t *val_ptr, uint8_t digits, uint8_t pad_mode)
{
  self->pad_mode = pad_mode;
  self->digits = digits;
  self->value = *val_ptr;
  return;
}

/* @k10d gui_numeric_label_set_color @ 0x1048f148
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_numeric_label_set_value 0x1048f138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_numeric_label_set_color(GuiNumericLabel *self, uint16_t color_idx)
{
  self->color_idx = color_idx;
  return;
}

/* @k10d gui_numeric_label_set_h_layout @ 0x1048f14e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_numeric_label_set_value 0x1048f138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_numeric_label_set_h_layout(GuiNumericLabel *self, uint16_t min_w, uint16_t h_align)
{
  self->min_w = min_w;
  self->h_align = h_align;
  return;
}

/* @k10d gui_numeric_label_render @ 0x1048f158
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 192_sr_cal_transfer (unit names are model-proposed)
 * purpose:
 *   Formats a string based on a flag in param_1 and sends it via a helper function.
 * summary:
 *   The function checks a byte at offset 0x27 in param_1. If zero, it calls
 *   format_string_to_buffer_10545140 with a global string pointer. If non-zero, it calls
 *   format_string_to_buffer_10545140 with a different global string, then processes the
 *   result to replace spaces with double spaces in a local buffer. It then constructs a
 *   stack structure containing fields from param_1 and the formatted string, and calls
 *   process_event_queue_entry_103fe55a with the result of
 *   get_or_init_static_buffer_103fe528 and this structure. The specific subsystem is not
 *   identifiable from the code alone.
 * @end */
void gui_numeric_label_render(GuiNumericLabel *self, uint32_t arg2, uint32_t arg3, void *fmt_extra)
{
  struct {   /* the stock frame: SP-0x58 .. SP+0x0, every local at its stock offset */
    char     out_str[12];
    char     tmp_str[8];
    char    *rec_ptr[2];
    uint16_t rec_x;
    uint16_t rec_y;
    uint32_t rec_y_plane;
    uint16_t rec_surf_w;
    uint16_t rec_surf_h;
    uint8_t  rec_alpha;
    uint8_t  _pad_29[1];
    uint16_t rec_min_w;
    uint16_t rec_h_align;
    uint16_t rec_min_h;
    uint16_t rec_tail[2];
    uint32_t arg_words[7];
    uint8_t  _pad_50[8];
  } _frm;
  uint8_t *scan_p;
  uint32_t font_eng;
  int idx;
  int next_idx;

  (void)arg2;
  (void)arg3;
  idx = ((int)self->digits - 1) * 4;
  if (self->pad_mode == 0) {
    format_string_to_buffer_10545140(_frm.out_str, *(char **)(idx + -0x7ffefbb4),
                                     (void *)(uint)self->value, fmt_extra);
  }
  else {
    format_string_to_buffer_10545140(_frm.tmp_str, *(char **)(idx + -0x7ffefbc8),
                                     (void *)(uint)self->value, fmt_extra);
    idx = 0;
    scan_p = (uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x50)) + 0x0;
    while (_frm.tmp_str[0] != '\0') {
      if (scan_p[-0x44] == ' ') {
        _frm.out_str[idx] = ' ';
        _frm.out_str[idx + 1] = ' ';
        idx = idx + 1;
      }
      else {
        _frm.out_str[idx] = scan_p[-0x44];
      }
      idx = idx + 1;
      _frm.tmp_str[0] = scan_p[-0x43];
      scan_p = scan_p + 1;
    }
    _frm.out_str[idx] = '\0';
  }
  font_eng = get_or_init_static_buffer_103fe528();
  _frm.rec_ptr[1] = _frm.out_str;
  _frm.rec_x = self->base.x;
  _frm.rec_y = self->base.y;
  _frm.rec_y_plane = self->base.y_plane;
  _frm.rec_surf_w = self->base.surf_w;
  _frm.rec_surf_h = self->base.surf_h;
  _frm.rec_alpha = self->base.alpha_en;
  _frm.rec_tail[1] = self->color_idx;
  _frm.rec_min_w = self->min_w;
  _frm.rec_h_align = self->h_align;
  _frm.rec_min_h = 0;
  _frm.rec_tail[0] = 3;
  idx = 0x1c;
  do {
    next_idx = idx + -4;
    *(uint32_t *)((int)&_frm.rec_tail[0] + idx) = *(uint32_t *)((int)_frm.rec_ptr + idx);
    idx = next_idx;
  } while (next_idx != 0);
  process_event_queue_entry_103fe55a((uint32_t *)font_eng, (uint32_t *)_frm.arg_words);
  return;
}
