/* @k10d allocate_and_init_object_1045bd94 @ 0x1045bd94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x10-byte object and initializes its fields via a series of setter calls.
 * summary:
 *   The function either uses the provided pointer or allocates a new 0x10-byte block from
 *   the heap. It then calls a sequence of initialization functions
 *   (alloc_and_zero_two_words_1045bc0e, alloc_and_zero_two_words_1045c3bc,
 *   store_word_to_pointer_1045bd48, write_field_at_offset_four_1045bd50,
 *   store_value_to_pointer_1045c510, write_field_at_offset_four_1045c518) to set up the
 *   object's state using the provided parameters. The final pointer is returned in r4.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

int allocate_and_init_object_1045bd94(uint32_t *obj,int field_a,int field_b,int field_c,int field_d)

{
  uint32_t *obj_second_half;

  if ((obj != (uint32_t *)0x0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x10), obj != (uint32_t *)0x0)) {
    gui_point_new_default((GuiPoint *)(void *)obj);
    obj_second_half = obj + 2;
    gui_size_new_default((GuiSize *)(void *)obj_second_half);
    gui_point_set_x((GuiPoint *)(void *)obj, field_a);
    gui_point_set_y((GuiPoint *)(void *)obj, field_b);
    gui_size_set_width((GuiSize *)(void *)obj_second_half, field_c - field_a);
    gui_size_set_height((GuiSize *)(void *)obj_second_half, field_d - field_b);
  }
  return (int)obj;
}
