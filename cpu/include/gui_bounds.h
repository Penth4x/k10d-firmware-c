/* ---------------------------------------------------------------------------
 * gui_bounds.h — GuiBounds class (0x10 bytes, 12 methods)
 *
 * 2D axis-aligned rectangle stored as { GuiPoint origin; GuiSize extent; },
 * where extent holds inclusive (width - 1, height - 1) deltas:
 *   gui_bounds_get_size() returns extent + (1, 1);
 *   gui_bounds_set_size() stores clamped(size - (1, 1)) into extent.
 * --------------------------------------------------------------------------- */
#ifndef K10D_GUI_BOUNDS_H
#define K10D_GUI_BOUNDS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "gui_point.h"
#include "gui_size.h"

typedef struct GuiBounds {
    GuiPoint origin; /* +0x00..+0x07: top-left (x, y) */
    GuiSize  extent; /* +0x08..+0x0f: inclusive (width-1, height-1) */
} GuiBounds;
_Static_assert(sizeof(GuiBounds) == 0x10, "GuiBounds size");
_Static_assert(offsetof(GuiBounds, origin) == 0x0, "GuiBounds.origin");
_Static_assert(offsetof(GuiBounds, extent) == 0x8, "GuiBounds.extent");

GuiBounds *gui_bounds_new_default(GuiBounds *self);
GuiBounds *gui_bounds_new_ltrb(GuiBounds *self, int32_t left, int32_t top, int32_t right, int32_t bottom);
GuiBounds *gui_bounds_new_pts(GuiBounds *self, const GuiPoint *tl, const GuiPoint *br);
void       gui_bounds_delete(GuiBounds *self, uint32_t flags);
uint32_t   gui_bounds_equals(const GuiBounds *self, const GuiBounds *other);
bool       gui_bounds_not_equals(const GuiBounds *self, const GuiBounds *other);
void       gui_bounds_set_ltrb(GuiBounds *self, int32_t left, int32_t top, int32_t right, int32_t bottom);
void       gui_bounds_set_origin(GuiBounds *self, const GuiPoint *origin);
void       gui_bounds_set_extent(GuiBounds *self, const GuiSize *extent);
void       gui_bounds_set_size(GuiBounds *self, const GuiSize *size);
void       gui_bounds_get_extent(GuiSize *out, const GuiBounds *self);
void       gui_bounds_get_size(GuiSize *out, const GuiBounds *self);

#endif /* K10D_GUI_BOUNDS_H */
