/* ---------------------------------------------------------------------------
 * gui_text_label.h — GuiTextLabel (vtable 0x105b3ee0, 0x34 bytes, 9 methods)
 *
 * Localized multi-language OSD text label drawable (Unit 191). Inherits
 * GuiDrawable; indexes str_table by active UI language (setting 0xa9) and
 * dispatches glyph rendering through the font engine (0x103fe55a).
 * --------------------------------------------------------------------------- */
#ifndef GUI_TEXT_LABEL_H
#define GUI_TEXT_LABEL_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"

typedef struct GuiTextLabel {
  GuiDrawable base;       /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3ee0) */
  uint16_t    color_idx;  /* +0x24: text color palette index (default 7) */
  uint16_t    min_w;      /* +0x26: minimum layout width */
  uint16_t    h_align;    /* +0x28: horizontal alignment / wrap mode */
  uint16_t    min_h;      /* +0x2a: minimum layout height */
  uint16_t    v_align;    /* +0x2c: vertical alignment / line spacing */
  uint16_t    pad_2e;     /* +0x2e */
  uint32_t    str_table;  /* +0x30: pointer to language-indexed string pointer array */
} GuiTextLabel;

_Static_assert(offsetof(GuiTextLabel, base)      == 0x00, "GuiTextLabel.base");
_Static_assert(offsetof(GuiTextLabel, color_idx) == 0x24, "GuiTextLabel.color_idx");
_Static_assert(offsetof(GuiTextLabel, min_w)     == 0x26, "GuiTextLabel.min_w");
_Static_assert(offsetof(GuiTextLabel, h_align)   == 0x28, "GuiTextLabel.h_align");
_Static_assert(offsetof(GuiTextLabel, min_h)     == 0x2a, "GuiTextLabel.min_h");
_Static_assert(offsetof(GuiTextLabel, v_align)   == 0x2c, "GuiTextLabel.v_align");
_Static_assert(offsetof(GuiTextLabel, str_table) == 0x30, "GuiTextLabel.str_table");
_Static_assert(sizeof(GuiTextLabel)              == 0x34, "GuiTextLabel size");

GuiTextLabel *gui_text_label_new(GuiTextLabel *self);
void          gui_text_label_delete(GuiTextLabel *self, uint flags);
void          gui_text_label_draw(GuiTextLabel *self);
void          gui_text_label_get_bounds(int out_rect, GuiTextLabel *self);
void          gui_text_label_set_text(GuiTextLabel *self, uint32_t str_table, uint16_t color_idx);
void          gui_text_label_set_color(GuiTextLabel *self, uint16_t color_idx);
void          gui_text_label_set_h_layout(GuiTextLabel *self, uint16_t min_w, uint16_t h_align);
void          gui_text_label_set_v_layout(GuiTextLabel *self, uint16_t min_h, uint16_t v_align);
void          gui_text_label_render(GuiTextLabel *self);

#endif /* GUI_TEXT_LABEL_H */
