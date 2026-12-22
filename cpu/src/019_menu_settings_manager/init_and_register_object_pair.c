/* @k10d init_and_register_object_pair @ 0x1036b824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "gui_size.h"

void init_and_register_object_pair(void)
{
  /* stock frame: obj at fp-0x18 (8 bytes, filled by init_object_with_two_ids_1052b824),
     pair at fp-0x10 (8 bytes); the obj's two words are copied into the pair */
  uint32_t obj[2];
  uint32_t pair[2];
  uint32_t *sram_block_ptr;
  uint32_t first_word;
  uint32_t field_at_4;

  gui_size_new_default((GuiSize *)(void *)pair);
  sram_block_ptr = (uint32_t *)get_or_init_sram_block_1052b6fc();
  init_object_with_two_ids_1052b824(obj, sram_block_ptr);
  pair[1] = obj[1];
  pair[0] = obj[0];
  gui_size_delete((GuiSize *)(void *)obj, 2);
  first_word = gui_size_get_width((const GuiSize *)(const void *)pair);
  field_at_4 = gui_size_get_height((const GuiSize *)(const void *)pair);
  gui_size_set((GuiSize *)(void *)(0x80018058/*SDRAM*/), first_word, field_at_4);
  gui_size_delete((GuiSize *)(void *)pair, 2);
  return;
}
