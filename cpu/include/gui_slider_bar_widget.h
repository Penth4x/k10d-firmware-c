#ifndef K10D_GUI_SLIDER_BAR_WIDGET_H
#define K10D_GUI_SLIDER_BAR_WIDGET_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "gui_leaf.h"
#include "gui_slider_bar.h"
#include <stddef.h>
#include <stdint.h>

typedef struct GuiSliderBarWidget {
    GuiLeaf base;                 /* +0x00..+0x0f (base.comp.data = GuiSliderBar*, dirty@+0x09, vtable@+0x0c) */
} GuiSliderBarWidget;

_Static_assert(sizeof(GuiSliderBarWidget) == 0x10, "GuiSliderBarWidget size");
_Static_assert(offsetof(GuiSliderBarWidget, base) == 0x00, "GuiSliderBarWidget.base");

void gui_slider_bar_widget_set_range(GuiSliderBarWidget *self, uint16_t lo, uint16_t hi);
GuiSliderBarWidget *gui_slider_bar_widget_new(GuiSliderBarWidget *self);
void gui_slider_bar_widget_delete(GuiSliderBarWidget *self, uint param_2);

#endif /* K10D_GUI_SLIDER_BAR_WIDGET_H */
