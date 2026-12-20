/* ---------------------------------------------------------------------------
 * gui_glyph_text.h — GuiGlyphText (cls_105b43cc, 0x40 bytes)
 * Units 196+197: 10 functions. Embeds GuiLeaf (GuiComponent, vtable@+0x0c,
 * dirty@+0x09), origin[2] @+0x10, and PtrVec glyph_vec @+0x18.
 * --------------------------------------------------------------------------- */
#ifndef GUI_GLYPH_TEXT_H
#define GUI_GLYPH_TEXT_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_leaf.h"
#include "ptr_vec.h"

/* GuiGlyphText (cls_105b43cc) — 0x40 bytes: inherits GuiLeaf + PtrVec of glyph bitmaps at +0x18 */
typedef struct GuiGlyphText {
  GuiLeaf  base;            /* +0x00..+0x0f: GuiComponent (drawable@0, id@4, visible@8, dirty@9, vtable@0x0c) */
  uint32_t origin[2];       /* +0x10..+0x17: 2-word (x, y) point */
  PtrVec   glyph_vec;       /* +0x18..+0x2f: PtrVec of glyph bitmaps (begin@+0x18, end@+0x1c, ..., vtable@+0x2c) */
  uint32_t scroll_offset;   /* +0x30: set by gui_glyph_text_set_scroll */
  uint16_t mode_word;       /* +0x34: set by gui_glyph_text_set_mode_and_flag */
  uint8_t  _pad_0x36[2];    /* +0x36..+0x37 */
  uint32_t field_0x38;      /* +0x38: set by gui_glyph_text_set_mode_and_flag */
  uint32_t field_0x3c;      /* +0x3c: init 7 */
} GuiGlyphText;

_Static_assert(sizeof(GuiGlyphText) == 0x40, "GuiGlyphText must be 0x40 bytes");
_Static_assert(offsetof(GuiGlyphText, base) == 0x00, "base at +0x00");
_Static_assert(offsetof(GuiGlyphText, origin) == 0x10, "origin at +0x10");
_Static_assert(offsetof(GuiGlyphText, glyph_vec) == 0x18, "glyph_vec at +0x18");
_Static_assert(offsetof(GuiGlyphText, scroll_offset) == 0x30, "scroll_offset at +0x30");
_Static_assert(offsetof(GuiGlyphText, mode_word) == 0x34, "mode_word at +0x34");
_Static_assert(offsetof(GuiGlyphText, field_0x38) == 0x38, "field_0x38 at +0x38");
_Static_assert(offsetof(GuiGlyphText, field_0x3c) == 0x3c, "field_0x3c at +0x3c");

/* ── GuiGlyphText methods (typed GuiGlyphText *self) ─────────────── */
void gui_glyph_text_draw(GuiGlyphText *self, const char *glyph_str);
void gui_glyph_text_copy_and_set_dirty(GuiGlyphText *self, void *src);
void gui_glyph_text_copy_bitmap_row(int dst, int src);
void gui_glyph_text_set_mode_and_flag(GuiGlyphText *self, uint16_t mode, uint32_t field_0x38);
GuiGlyphText *gui_glyph_text_new(GuiGlyphText *obj);
uint32_t gui_glyph_text_push_param(uint32_t value);
void gui_glyph_text_render_pass(void *self, void *param_2, void *param_3, void *param_4);
void gui_glyph_text_delete(GuiGlyphText *self, uint flags);
void gui_glyph_text_set_scroll(GuiGlyphText *self, uint32_t offset);
void gui_glyph_text_init_table(void);

#endif /* GUI_GLYPH_TEXT_H */
