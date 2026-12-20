/* ---------------------------------------------------------------------------
 * gui_numeric_label.h — GuiNumericLabel (vtable 0x105b3f00, 0x30 bytes, 8 methods)
 *
 * Formatted numeric OSD label drawable (Units 191+192). Inherits GuiDrawable;
 * formats an unsigned 16-bit integer with configurable digit count & padding
 * and renders via the font engine (0x103fe55a).
 * --------------------------------------------------------------------------- */
#ifndef GUI_NUMERIC_LABEL_H
#define GUI_NUMERIC_LABEL_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"

typedef struct GuiNumericLabel {
  GuiDrawable base;       /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3f00) */
  uint16_t    value;      /* +0x24: numeric value to display */
  uint8_t     digits;     /* +0x26: digit width (1..5, default 5) */
  uint8_t     pad_mode;   /* +0x27: 0 = zero-pad, nonzero = space-pad doubled */
  uint16_t    color_idx;  /* +0x28: text color palette index (default 7) */
  uint16_t    min_w;      /* +0x2a: minimum layout width */
  uint16_t    h_align;    /* +0x2c: horizontal alignment */
  uint16_t    pad_2e;     /* +0x2e */
} GuiNumericLabel;

_Static_assert(offsetof(GuiNumericLabel, base)      == 0x00, "GuiNumericLabel.base");
_Static_assert(offsetof(GuiNumericLabel, value)     == 0x24, "GuiNumericLabel.value");
_Static_assert(offsetof(GuiNumericLabel, digits)    == 0x26, "GuiNumericLabel.digits");
_Static_assert(offsetof(GuiNumericLabel, pad_mode)  == 0x27, "GuiNumericLabel.pad_mode");
_Static_assert(offsetof(GuiNumericLabel, color_idx) == 0x28, "GuiNumericLabel.color_idx");
_Static_assert(offsetof(GuiNumericLabel, min_w)     == 0x2a, "GuiNumericLabel.min_w");
_Static_assert(offsetof(GuiNumericLabel, h_align)   == 0x2c, "GuiNumericLabel.h_align");
_Static_assert(sizeof(GuiNumericLabel)              == 0x30, "GuiNumericLabel size");

GuiNumericLabel *gui_numeric_label_new(GuiNumericLabel *self);
void             gui_numeric_label_delete(GuiNumericLabel *self, uint flags);
void             gui_numeric_label_draw(GuiNumericLabel *self, uint32_t arg2, uint32_t arg3, uint32_t arg4);
void             gui_numeric_label_get_bounds(int out_rect, GuiNumericLabel *self);
void             gui_numeric_label_set_value(GuiNumericLabel *self, uint16_t *val_ptr, uint8_t digits, uint8_t pad_mode);
void             gui_numeric_label_set_color(GuiNumericLabel *self, uint16_t color_idx);
void             gui_numeric_label_set_h_layout(GuiNumericLabel *self, uint16_t min_w, uint16_t h_align);
void             gui_numeric_label_render(GuiNumericLabel *self, uint32_t arg2, uint32_t arg3, void *fmt_extra);

#endif /* GUI_NUMERIC_LABEL_H */
