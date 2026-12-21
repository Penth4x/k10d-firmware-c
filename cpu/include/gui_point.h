#ifndef K10D_GUI_POINT_H
#define K10D_GUI_POINT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * GuiPoint (0x08 bytes, 12 methods) — 2D integer coordinate pair (x, y)
 * used across the K10D GUI/OSD layout and drawing subsystem.
 */
typedef struct GuiPoint {
    int32_t x; /* +0x00 */
    int32_t y; /* +0x04 */
} GuiPoint;
_Static_assert(sizeof(GuiPoint) == 0x8, "GuiPoint size");
_Static_assert(offsetof(GuiPoint, x) == 0x0, "GuiPoint.x");
_Static_assert(offsetof(GuiPoint, y) == 0x4, "GuiPoint.y");

void      gui_point_new_default(GuiPoint *self);
GuiPoint *gui_point_new(GuiPoint *self, int32_t x, int32_t y);
void      gui_point_delete(GuiPoint *self, uint32_t flags);
uint32_t  gui_point_equals(const GuiPoint *self, const GuiPoint *other);
bool      gui_point_not_equals(const GuiPoint *self, const GuiPoint *other);
void      gui_point_add(GuiPoint *out, const GuiPoint *a, const GuiPoint *b);
void      gui_point_sub(GuiPoint *out, const GuiPoint *a, const GuiPoint *b);
void      gui_point_set(GuiPoint *self, int32_t x, int32_t y);
void      gui_point_set_x(GuiPoint *self, int32_t x);
int32_t   gui_point_get_x(const GuiPoint *self);
void      gui_point_set_y(GuiPoint *self, int32_t y);
int32_t   gui_point_get_y(const GuiPoint *self);

#endif /* K10D_GUI_POINT_H */
