/* ---------------------------------------------------------------------------
 * gui_slider_bar.h — GuiSliderBar (vtable 0x105b3ec0, 0x30 bytes, 7 methods)
 *
 * Horizontal OSD slider/bar drawable (Unit 191). Inherits GuiDrawable; owns
 * a GuiRleIcon track (icon_id 0x103, 240px wide) and a GuiFilledRect thumb
 * (8x24px, color 2) positioned proportionally to value / (max_val - 1).
 * --------------------------------------------------------------------------- */
#ifndef GUI_SLIDER_BAR_H
#define GUI_SLIDER_BAR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"
#include "gui_filled_rect.h"
#include "gui_rle_icon.h"

typedef struct GuiSliderBar {
  GuiDrawable    base;        /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3ec0) */
  uint16_t       value;       /* +0x24: current slider position index */
  uint16_t       max_val;     /* +0x26: total number of slider steps */
  GuiRleIcon    *track_icon;  /* +0x28: owned track background icon (0x103) */
  GuiFilledRect *thumb_rect;  /* +0x2c: owned 8x24 thumb indicator rect */
} GuiSliderBar;

_Static_assert(offsetof(GuiSliderBar, base)       == 0x00, "GuiSliderBar.base");
_Static_assert(offsetof(GuiSliderBar, value)      == 0x24, "GuiSliderBar.value");
_Static_assert(offsetof(GuiSliderBar, max_val)    == 0x26, "GuiSliderBar.max_val");
_Static_assert(offsetof(GuiSliderBar, track_icon) == 0x28, "GuiSliderBar.track_icon");
_Static_assert(offsetof(GuiSliderBar, thumb_rect) == 0x2c, "GuiSliderBar.thumb_rect");
_Static_assert(sizeof(GuiSliderBar)               == 0x30, "GuiSliderBar size");

GuiSliderBar *gui_slider_bar_new(GuiSliderBar *self);
GuiSliderBar *gui_slider_bar_new_init(GuiSliderBar *self, int geom_src,
                                      uint32_t x, uint32_t y,
                                      ushort value, ushort max_val,
                                      uint8_t alpha_en, uint8_t dirty);
void          gui_slider_bar_delete(GuiSliderBar *self, uint flags);
void          gui_slider_bar_draw(GuiSliderBar *self);
void          gui_slider_bar_get_bounds(int out_rect, GuiSliderBar *self);
void          gui_slider_bar_set_range(GuiSliderBar *self, uint16_t value, uint16_t max_val);
void          gui_slider_bar_render(GuiSliderBar *self);

#endif /* GUI_SLIDER_BAR_H */
