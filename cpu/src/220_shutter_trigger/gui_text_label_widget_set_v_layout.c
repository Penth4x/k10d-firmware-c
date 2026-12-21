/* @k10d call_helper_and_set_flag_104b7744 @ 0x104b7744
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label.h"

void gui_text_label_widget_set_v_layout(uint32_t *obj_ptr_slot, uint16_t word_a, uint16_t word_b)

{
  gui_text_label_set_v_layout((GuiTextLabel *)(uintptr_t)((void *)*obj_ptr_slot), word_a, word_b);
  ((uint8_t *)obj_ptr_slot)[9] = 1;
  return;
}
