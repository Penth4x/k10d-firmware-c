#ifndef K10D_GUI_TEXT_LABEL_WIDGET_H
#define K10D_GUI_TEXT_LABEL_WIDGET_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void gui_text_label_widget_set_color(int *param_1,void *param_2,void *param_3,void *param_4);
void gui_text_label_widget_set_color_alt(uint32_t, uint32_t, uint32_t, uint32_t);
void gui_text_label_widget_set_h_layout(uint32_t *obj_slot_ptr, uint16_t word_a, uint16_t word_b);
void gui_text_label_widget_set_v_layout(uint32_t *obj_ptr_slot, uint16_t word_a, uint16_t word_b);
cls_105b49ec * gui_text_label_widget_new(cls_105b8a9c *this_ptr);
void gui_text_label_widget_delete(cls_105b8a9c *param_1,uint param_2);

#endif /* K10D_GUI_TEXT_LABEL_WIDGET_H */
