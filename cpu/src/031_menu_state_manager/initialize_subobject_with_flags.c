/* @k10d initialize_subobject_with_flags @ 0x10370e44
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 031_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x18 of param_1 by copying fields and setting state
 *   flags based on a global condition.
 * summary:
 *   The function takes a pointer param_1 and operates on the sub-structure at param_1 +
 *   0x18. It calls register_two_menu_items_1038f2dc with two 16-bit values read from a
 *   pointer stored at param_1 + 0x70, and copies a byte from that same source to param_1 +
 *   0x74. It then calls invoke_virtual_method_on_object_1038f332. If the global
 *   DAT_80015f14 is zero, it calls invoke_virtual_method_on_object_1038f2ae with 0.
 *   Otherwise, it prepares a stack buffer, calls copy_two_words_from_param2, extracts two
 *   16-bit values via return_first_word_1045c514 and read_struct_field_at_offset_4, and
 *   calls register_menu_item_with_data_1038f248 and
 *   invoke_virtual_method_on_object_1038f2ae with 1, followed by
 *   free_heap_if_flagged_1045c402. The specific camera subsystem is not identifiable from
 *   the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_subobject_with_flags(int parent_obj)

{
  struct {
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
  } menu_cfg;
  uint32_t word_val;
  cls_1055a164 *sub_obj;
  uint32_t scratch_buf[4];

  sub_obj = (cls_1055a164 *)(parent_obj + 0x18);
  register_two_menu_items_1038f2dc(
      (int)sub_obj,
      (uint16_t)(*(uint16_t *)(*(int *)(parent_obj + 0x70) + 4)),
      (uint16_t)(*(uint16_t *)(*(int *)(parent_obj + 0x70) + 6)));
  *(uint8_t *)(parent_obj + 0x74) = *(uint8_t *)(*(int *)(parent_obj + 0x70) + 0x28);
  invoke_virtual_method_on_object_1038f332((int)sub_obj,(uint)*(uint8_t *)(parent_obj + 0x74));
  if (DAT_80015f14/*SDRAM*/ == '\0') {
    invoke_virtual_method_on_object_1038f2ae((int)sub_obj, 0);
  }
  else {
    menu_cfg.uStack_28 = _DAT_80015d24/*SDRAM*/;
    menu_cfg.uStack_24 = _DAT_80015d28/*SDRAM*/;
    menu_cfg.uStack_20 = _DAT_80015d2c/*SDRAM*/;
    copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
    word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
    menu_cfg.uStack_1c = (short)word_val;
    word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
    menu_cfg.uStack_1a = (uint16_t)word_val;
    register_menu_item_with_data_1038f248(sub_obj, 1, &menu_cfg.uStack_28);
    invoke_virtual_method_on_object_1038f2ae((int)sub_obj, 1);
    gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  }
  return;
}
