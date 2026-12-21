/* @k10d call_helper_and_set_flag_104b7726 @ 0x104b7726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label.h"

void gui_text_label_widget_set_h_layout(uint32_t *obj_slot_ptr, uint16_t word_a, uint16_t word_b)

{
  gui_text_label_set_h_layout((GuiTextLabel *)(uintptr_t)((void *)*obj_slot_ptr), word_a, word_b);
  ((uint8_t *)obj_slot_ptr)[9] = 1;
  return;
}
