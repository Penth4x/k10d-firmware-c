/* ---------------------------------------------------------------------------
 * gui_histogram_base.h — GuiHistogramBase (vtable 0x105b3d34, 0x34 bytes, 6 methods)
 *
 * Abstract base class for K10D playback histogram drawables (Unit 189;
 * subclasses in Unit 279: cls_105d71e4 compact 288x120 & cls_105d722c wide 480x168).
 * Owns a child GuiFilledRect used to draw individual histogram bars & gridlines.
 * --------------------------------------------------------------------------- */
#ifndef GUI_HISTOGRAM_BASE_H
#define GUI_HISTOGRAM_BASE_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"
#include "gui_filled_rect.h"

typedef struct GuiHistogramBase {
  GuiDrawable    base;       /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3d34) */
  uint32_t       data_src;   /* +0x24: histogram bin descriptor pointer */
  uint16_t       width;      /* +0x28: bounding box width */
  uint16_t       height;     /* +0x2a: bounding box height */
  uint16_t       bar_color;  /* +0x2c: bar palette color index (default 7) */
  uint16_t       pad_2e;     /* +0x2e */
  GuiFilledRect *bar_rect;   /* +0x30: owned GuiFilledRect (0x2c bytes) */
} GuiHistogramBase;

_Static_assert(offsetof(GuiHistogramBase, base)      == 0x00, "GuiHistogramBase.base");
_Static_assert(offsetof(GuiHistogramBase, data_src)  == 0x24, "GuiHistogramBase.data_src");
_Static_assert(offsetof(GuiHistogramBase, width)     == 0x28, "GuiHistogramBase.width");
_Static_assert(offsetof(GuiHistogramBase, height)    == 0x2a, "GuiHistogramBase.height");
_Static_assert(offsetof(GuiHistogramBase, bar_color) == 0x2c, "GuiHistogramBase.bar_color");
_Static_assert(offsetof(GuiHistogramBase, bar_rect)  == 0x30, "GuiHistogramBase.bar_rect");
_Static_assert(sizeof(GuiHistogramBase)              == 0x34, "GuiHistogramBase size");

GuiHistogramBase *gui_histogram_base_new(GuiHistogramBase *self);
GuiHistogramBase *gui_histogram_base_new_init(GuiHistogramBase *self, int geom_src,
                                              uint32_t x, uint32_t y, uint32_t data_src,
                                              uint16_t width, uint16_t height,
                                              uint16_t bar_color,
                                              uint8_t alpha_en, uint8_t dirty);
void              gui_histogram_base_delete(GuiHistogramBase *self, uint flags);
void              gui_histogram_base_get_bounds(int out_rect, GuiHistogramBase *self);
void              gui_histogram_base_set_data(GuiHistogramBase *self, uint32_t data_src, uint16_t bar_color);
void              gui_histogram_base_draw_bar(GuiHistogramBase *self, uint32_t x, uint32_t y,
                                              uint32_t width, uint16_t height, uint16_t color_idx);

#endif /* GUI_HISTOGRAM_BASE_H */
