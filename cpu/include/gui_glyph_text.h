/* ──────────────────────────────────────────────────────────────────────
 * gui_glyph_text.h — GuiGlyphText (cls_105b43cc, 0x40 bytes)
 * Units 196+197: 9 methods. Real typed GuiGlyphText *self signatures.
 * ────────────────────────────────────────────────────────────────────── */
#ifndef GUI_GLYPH_TEXT_H
#define GUI_GLYPH_TEXT_H

#include <stdint.h>
#include "frv_intrinsics.h"
#include "ptr_vec.h"

/* GuiGlyphText (cls_105b43cc) — 0x40 bytes: inherits GuiLeaf + PtrVec of glyph bitmaps at +0x18 */
typedef struct GuiGlyphText {
  const void *vtable;         /* +0x00 */
  uint8_t _pad_0x4[0x5];      /* +0x04 */
  uint8_t dirty_byte;         /* +0x09: set by draw/copy operations */
  uint8_t _pad_0xa[0x2];      /* +0x0a */
  uint32_t field_0xc;         /* +0x0c */
  uint32_t field_0x10;        /* +0x10 */
  uint8_t _pad_0x14[0x4];     /* +0x14 */
  uint32_t glyph_vec_start;   /* +0x18: PtrVec of glyph bitmaps (start) */
  uint32_t glyph_vec_end;     /* +0x1c: PtrVec of glyph bitmaps (end) */
  uint8_t _pad_0x20[0x10];    /* +0x20 */
  uint32_t scroll_offset;     /* +0x30: set by gui_glyph_text_set_scroll */
  uint16_t mode_word;         /* +0x34: set by gui_glyph_text_set_mode_and_flag */
  uint8_t _pad_0x36[0x2];     /* +0x36 */
  uint32_t field_0x38;        /* +0x38: set by gui_glyph_text_set_mode_and_flag */
  uint32_t field_0x3c;        /* +0x3c */
} GuiGlyphText;

_Static_assert(sizeof(GuiGlyphText) == 0x40, "GuiGlyphText must be 0x40 bytes");
_Static_assert(offsetof(GuiGlyphText, dirty_byte) == 0x9, "dirty_byte at +0x09");
_Static_assert(offsetof(GuiGlyphText, glyph_vec_start) == 0x18, "glyph_vec_start at +0x18");
_Static_assert(offsetof(GuiGlyphText, scroll_offset) == 0x30, "scroll_offset at +0x30");
_Static_assert(offsetof(GuiGlyphText, mode_word) == 0x34, "mode_word at +0x34");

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
