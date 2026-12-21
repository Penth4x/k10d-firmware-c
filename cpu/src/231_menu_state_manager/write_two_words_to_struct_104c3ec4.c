/* @k10d write_two_words_to_struct_104c3ec4 @ 0x104c3ec4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

void write_two_words_to_struct_104c3ec4(int param_1,uint32_t *param_2)

{
  uint uVar1;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  gui_size_set_width((GuiSize *)(void *)(param_1 + 0x2c), uVar1 & 0xffff);
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  gui_size_set_height((GuiSize *)(void *)(param_1 + 0x2c), uVar1 & 0xffff);
  return;
}
