/* @k10d configure_subobject_with_two_values @ 0x10367d2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x18 by setting four fields and appending a two-word
 *   payload built from two helper calls.
 * summary:
 *   The function takes a base pointer in param_1 and operates on the sub-object at
 *   param_1+0x18. It calls four setter-like functions
 *   (dispatch_virtual_calls_on_nine_objects, register_two_menu_items_1037fa96,
 *   register_menu_item_and_set_flag_1037faf4, register_and_set_two_menu_items) with
 *   constants and values read from offsets 0xa0 and 0xa2 of the parent object. It then
 *   constructs a local 8-byte structure using two calls to return_first_word_1045c514 and
 *   read_struct_field_at_offset_4 (each preceded by copy_two_words_from_param2 and followed
 *   by free_heap_if_flagged_1045c402), and finally passes this structure to
 *   copy_menu_item_and_register_1037fa30 along with a global pointer. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void configure_subobject_with_two_values(cls_10558da4 *obj)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;  /* +0x0e */
  } cfg_block;
  uint32_t word_val;
  cls_10558da4 *subobj;
  uint32_t scratch_buf[2];
  uint16_t field_0xa0;
  uint8_t  field_0xa2;

  subobj = (cls_10558da4 *)((int)obj + 0x18);
  dispatch_virtual_calls_on_nine_objects((int)subobj, 0);
  register_two_menu_items_1037fa96((int)subobj,
      (uint16_t)(_DAT_80015d3c/*SDRAM*/),
      (uint16_t)(_DAT_80015d3e/*SDRAM*/));
  field_0xa0 = *(short *)((int)obj + 0xa0);
  register_menu_item_and_set_flag_1037faf4((int)subobj, field_0xa0);
  field_0xa2 = *(byte *)((int)obj + 0xa2);
  register_and_set_two_menu_items((int)subobj, (uint)field_0xa2);
  cfg_block.uStack_20 = _DAT_80015d24/*SDRAM*/;
  cfg_block.uStack_1c = _DAT_80015d28/*SDRAM*/;
  cfg_block.uStack_18 = _DAT_80015d2c/*SDRAM*/;
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
  word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  cfg_block.uStack_14 = (short)word_val;
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
  word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  cfg_block.uStack_12 = (short)word_val;
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  copy_menu_item_and_register_1037fa30(subobj, (uint)DAT_80015f14/*SDRAM*/, &cfg_block.uStack_20);
  return;
}
