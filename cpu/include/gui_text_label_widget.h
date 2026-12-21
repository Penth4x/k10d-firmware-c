#ifndef K10D_GUI_TEXT_LABEL_WIDGET_H
#define K10D_GUI_TEXT_LABEL_WIDGET_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "gui_leaf.h"
#include "gui_text_label.h"
#include <stddef.h>
#include <stdint.h>

typedef struct GuiTextLabelWidget {
    GuiLeaf base;                 /* +0x00..+0x0f (base.comp.data = GuiTextLabel*, dirty@+0x09, vtable@+0x0c) */
} GuiTextLabelWidget;

_Static_assert(sizeof(GuiTextLabelWidget) == 0x10, "GuiTextLabelWidget size");
_Static_assert(offsetof(GuiTextLabelWidget, base) == 0x00, "GuiTextLabelWidget.base");

void gui_text_label_widget_set_color(GuiTextLabelWidget *self, void *color, void *param_3, void *param_4);
void gui_text_label_widget_set_color_alt(GuiTextLabelWidget *self, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
void gui_text_label_widget_set_h_layout(GuiTextLabelWidget *self, uint16_t word_a, uint16_t word_b);
void gui_text_label_widget_set_v_layout(GuiTextLabelWidget *self, uint16_t word_a, uint16_t word_b);
GuiTextLabelWidget *gui_text_label_widget_new(GuiTextLabelWidget *self);
void gui_text_label_widget_delete(GuiTextLabelWidget *self, uint param_2);

#endif /* K10D_GUI_TEXT_LABEL_WIDGET_H */
