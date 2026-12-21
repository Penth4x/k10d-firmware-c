#ifndef K10D_GUI_SLIDER_BAR_WIDGET_H
#define K10D_GUI_SLIDER_BAR_WIDGET_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void gui_slider_bar_widget_set_range(int *param_1,uint16_t param_2,uint16_t param_3);
cls_105b49ec * gui_slider_bar_widget_new(cls_105b8bc4 *param_1);
void gui_slider_bar_widget_delete(cls_105b8bc4 *param_1,uint param_2);

#endif /* K10D_GUI_SLIDER_BAR_WIDGET_H */
