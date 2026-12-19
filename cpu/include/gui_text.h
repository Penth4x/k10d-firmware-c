/* ---------------------------------------------------------------------------
 * gui_text.h — GuiTextComponent widget class (vtable 0x105b46cc, 0x18 bytes, 6 methods)
 *
 * Leaf text widget extending GuiLeaf with a heap-allocated 0x280-byte
 * GuiTextBuffer for Shift-JIS / ASCII label rendering.
 * --------------------------------------------------------------------------- */
#ifndef GUI_TEXT_H
#define GUI_TEXT_H

#include "gui_leaf.h"

/* ---------------------------------------------------------------------------
 * GuiTextBuffer — 0x08 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiTextBuffer {
  uint8_t   *data;              /* +0x00: heap_alloc_2(0x280) text storage  */
  uint16_t   format_flags;      /* +0x04: text formatting flags (init 0)    */
  uint16_t   byte_len;          /* +0x06: current text length in bytes      */
} GuiTextBuffer;

typedef char _gui_textbuf_size_check[(sizeof(GuiTextBuffer) == 0x08) ? 1 : -1];
typedef char _gui_textbuf_off_data_check[(offsetof(GuiTextBuffer, data) == 0x00) ? 1 : -1];
typedef char _gui_textbuf_off_flags_check[(offsetof(GuiTextBuffer, format_flags) == 0x04) ? 1 : -1];
typedef char _gui_textbuf_off_len_check[(offsetof(GuiTextBuffer, byte_len) == 0x06) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiTextComponent — cls_105b46cc, 0x18 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiTextComponent {
  GuiLeaf       base;           /* +0x00..+0x0f                             */
  GuiTextBuffer text_buf;       /* +0x10..+0x17: text buffer                */
} GuiTextComponent;

typedef char _gui_textcomp_size_check[(sizeof(GuiTextComponent) == 0x18) ? 1 : -1];
typedef char _gui_textcomp_off_textbuf_check[(offsetof(GuiTextComponent, text_buf) == 0x10) ? 1 : -1];

void              gui_text_set_buffer_ex(GuiTextComponent *self, const void *src,
                                         uint32_t unused1, uint32_t unused2, uint16_t len);
void              gui_text_set_buffer_copy(GuiTextComponent *self, const void *src, uint32_t style);
void              gui_text_set_buffer(GuiTextComponent *self, const GuiTextBuffer *src, uint32_t style);
void              gui_text_get_metrics(void *out_metrics, GuiTextComponent *self);
GuiTextComponent *gui_text_component_new(GuiTextComponent *self);
void              gui_text_component_delete(GuiTextComponent *self, uint flags);

#endif /* GUI_TEXT_H */
