/* @k10d read_two_shorts_and_store_10392d36 @ 0x10392d36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 040_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

void read_two_shorts_and_store_10392d36(int param_1)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;  /* +0x0e */
  
  uint8_t tail_[6];
} _cfg_20;
  uint32_t uVar1;
  uint32_t auStack_28 [2];
  
  _cfg_20.uStack_20 = uRam8001a0a0;
  _cfg_20.uStack_1c = uRam8001a0a4;
  _cfg_20.uStack_18 = uRam8001a0a8;
  copy_two_words_from_param2((int)auStack_28,-0x7ffe5f80);
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)auStack_28);
  _cfg_20.uStack_14 = (short)uVar1;
  gui_size_delete((GuiSize *)(void *)auStack_28, 2);
  copy_two_words_from_param2((int)auStack_28,-0x7ffe5f80);
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)auStack_28);
  _cfg_20.uStack_12 = (short)uVar1;
  gui_size_delete((GuiSize *)(void *)auStack_28, 2);
  copy_four_words_and_call_callback_10398366(param_1 + 0xc,&_cfg_20.uStack_20);
  return;
}
