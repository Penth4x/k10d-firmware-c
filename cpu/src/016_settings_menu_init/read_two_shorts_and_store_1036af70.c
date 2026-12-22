/* @k10d read_two_shorts_and_store_1036af70 @ 0x1036af70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void read_two_shorts_and_store_1036af70(void *param_1)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
  } cfg_block;
  uint32_t word_val;
  uint32_t scratch_buf[2];

  cfg_block.uStack_20 = _DAT_80015d24/*SDRAM*/;
  cfg_block.uStack_1c = _DAT_80015d28/*SDRAM*/;
  cfg_block.uStack_18 = _DAT_80015d2c/*SDRAM*/;
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
  word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  cfg_block.uStack_14 = (short)word_val;
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
  word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  cfg_block.uStack_12 = (uint16_t)word_val;
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  copy_menu_item_and_register_10387f26((cls_105595a8 *)((int)param_1 + 0x14),
                                       (uint)DAT_80015f14/*SDRAM*/,
                                       &cfg_block.uStack_20);
  return;
}
