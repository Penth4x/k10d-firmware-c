#ifndef K10D_GUI_SIZE_H
#define K10D_GUI_SIZE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * GuiSize (0x08 bytes, 12 methods) — 2D unsigned dimensions (width, height)
 * used across the K10D GUI/OSD layout and drawing subsystem.
 */
typedef struct GuiSize {
    uint32_t width;  /* +0x00 */
    uint32_t height; /* +0x04 */
} GuiSize;
_Static_assert(sizeof(GuiSize) == 0x8, "GuiSize size");
_Static_assert(offsetof(GuiSize, width) == 0x0, "GuiSize.width");
_Static_assert(offsetof(GuiSize, height) == 0x4, "GuiSize.height");

void     gui_size_new_default(GuiSize *self);
GuiSize *gui_size_new(GuiSize *self, uint32_t width, uint32_t height);
void     gui_size_delete(GuiSize *self, uint32_t flags);
uint32_t gui_size_equals(const GuiSize *self, const GuiSize *other);
bool     gui_size_not_equals(const GuiSize *self, const GuiSize *other);
void     gui_size_add(GuiSize *out, const GuiSize *a, const GuiSize *b);
void     gui_size_sub_clamped(GuiSize *out, const GuiSize *a, const GuiSize *b);
void     gui_size_set(GuiSize *self, uint32_t width, uint32_t height);
void     gui_size_set_width(GuiSize *self, uint32_t width);
uint32_t gui_size_get_width(const GuiSize *self);
void     gui_size_set_height(GuiSize *self, uint32_t height);
uint32_t gui_size_get_height(const GuiSize *self);

#endif /* K10D_GUI_SIZE_H */
