/* @k10d allocate_and_register_buffer_blocks @ 0x1036ff94
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 028_sr_settings_init (unit names are model-proposed)
 * purpose:
 *   Allocates one to four heap blocks based on object state and registers them via
 *   dispatch_seven_param_call.
 * summary:
 *   Checks a flag at offset 0xb4 in param_1. If zero, allocates a single block and calls
 *   dispatch_seven_param_call with count 1. If non-zero, reads four sub-objects from
 *   param_1+0x58, allocates four blocks, and calls dispatch_seven_param_call with count
 *   0xf. Finally, releases the local descriptors via free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

void allocate_and_register_buffer_blocks(cls_10557f3c *obj, uint32_t *out_block_a,
                 uint32_t *out_block_b, uint32_t *out_block_c, uint32_t *out_block_d)

{
  uint32_t *desc_ptr;
  uint32_t *desc_ptr_c;
  uint32_t *desc_ptr_d;
  uint32_t *dispatch_ptrs;
  uint32_t *zero_args;
  int tmp;
  uint32_t alloc_result;
  int sub_obj_base;
  uint8_t zero_arg_buf[12];
  uint32_t desc_a[2];
  uint32_t sub_obj_buf[2];
  uint32_t desc_array[7];
  uint32_t desc_d[2];

  dispatch_ptrs = (uint32_t *)zero_arg_buf;
  zero_args = (uint32_t *)zero_arg_buf;
  if (obj->field_0xb4 == 0) {
    register_menu_item_and_copy_data((int)(desc_a), (int)obj + 0x30);
    desc_ptr = desc_a;
    tmp = gui_size_get_width((const GuiSize *)(const void *)desc_ptr);
    alloc_result = heap_alloc_2(tmp);
    *out_block_a = alloc_result;
    alloc_result = gui_size_get_width((const GuiSize *)(const void *)desc_ptr);
    *(short *)((int)out_block_a + 6) = (short)alloc_result;
    alloc_result = gui_size_get_height((const GuiSize *)(const void *)desc_ptr);
    *(short *)(out_block_a + 1) = (short)alloc_result;
    zero_args[0] = 0;
    zero_args[1] = 0;
    zero_args[2] = 0;
    dispatch_seven_param_call((void *)obj, 0x80015af0/*SDRAM*/, 1,
                              out_block_a, zero_args[0], zero_args[1], zero_args[2]);
  }
  else {
    sub_obj_base = (int)obj + 0x58;
    copy_selected_8_byte_block((int)(sub_obj_buf), (int)(sub_obj_base), (int)(0));
    desc_array[2] = sub_obj_buf[1];
    desc_array[1] = sub_obj_buf[0];
    copy_selected_8_byte_block((int)(sub_obj_buf), (int)(sub_obj_base), (int)(1));
    desc_array[4] = sub_obj_buf[1];
    desc_array[3] = sub_obj_buf[0];
    copy_selected_8_byte_block((int)(desc_array + 5), (int)(sub_obj_base), (int)(2));
    copy_selected_8_byte_block((int)(desc_d), (int)(sub_obj_base), (int)(3));
    desc_ptr = desc_array + 1;
    tmp = gui_size_get_width((const GuiSize *)(const void *)desc_ptr);
    alloc_result = heap_alloc_2(tmp);
    *out_block_a = alloc_result;
    alloc_result = gui_size_get_width((const GuiSize *)(const void *)desc_ptr);
    *(short *)((int)out_block_a + 6) = (short)alloc_result;
    alloc_result = gui_size_get_height((const GuiSize *)(const void *)desc_ptr);
    *(short *)(out_block_a + 1) = (short)alloc_result;
    desc_ptr_c = desc_array + 3;
    tmp = gui_size_get_width((const GuiSize *)(const void *)desc_ptr_c);
    alloc_result = heap_alloc_2(tmp);
    *out_block_b = alloc_result;
    alloc_result = gui_size_get_width((const GuiSize *)(const void *)desc_ptr_c);
    *(short *)((int)out_block_b + 6) = (short)alloc_result;
    alloc_result = gui_size_get_height((const GuiSize *)(const void *)desc_ptr_c);
    *(short *)(out_block_b + 1) = (short)alloc_result;
    desc_ptr_d = desc_array + 5;
    tmp = gui_size_get_width((const GuiSize *)(const void *)desc_ptr_d);
    alloc_result = heap_alloc_2(tmp);
    *out_block_c = alloc_result;
    alloc_result = gui_size_get_width((const GuiSize *)(const void *)desc_ptr_d);
    *(short *)((int)out_block_c + 6) = (short)alloc_result;
    alloc_result = gui_size_get_height((const GuiSize *)(const void *)desc_ptr_d);
    *(short *)(out_block_c + 1) = (short)alloc_result;
    tmp = gui_size_get_width((const GuiSize *)(const void *)desc_d);
    alloc_result = heap_alloc_2(tmp);
    *out_block_d = alloc_result;
    alloc_result = gui_size_get_width((const GuiSize *)(const void *)desc_d);
    *(short *)((int)out_block_d + 6) = (short)alloc_result;
    alloc_result = gui_size_get_height((const GuiSize *)(const void *)desc_d);
    *(short *)(out_block_d + 1) = (short)alloc_result;
    dispatch_ptrs[0] = (uint32_t)out_block_b;
    dispatch_ptrs[2] = (uint32_t)out_block_d;
    dispatch_ptrs[1] = (uint32_t)out_block_c;
    dispatch_seven_param_call((void *)obj, 0x80015af0/*SDRAM*/, 0xf,
                              out_block_a, dispatch_ptrs[0], dispatch_ptrs[1], dispatch_ptrs[2]);
    gui_size_delete((GuiSize *)(void *)desc_d, 2);
    gui_size_delete((GuiSize *)(void *)desc_ptr_d, 2);
    gui_size_delete((GuiSize *)(void *)desc_ptr_c, 2);
  }
  gui_size_delete((GuiSize *)(void *)desc_ptr, 2);
  return;
}
