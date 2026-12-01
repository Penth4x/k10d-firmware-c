/* @k10d write_four_values_and_interval @ 0x1036ae02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Computes four 16-bit values and an interval, then writes them to an object at offset
 *   0x3c.
 * summary:
 *   The function initializes a local structure via copy_two_words_from_param2. It
 *   determines an interval value (either 5 or a computed value from
 *   read_struct_field_at_index_104c2890) based on the state of DAT_800043a0. It retrieves
 *   two pairs of 16-bit values from memory addresses 0x80018058 and the local structure
 *   using return_first_word_1045c514 and read_struct_field_at_offset_4. These values, along
 *   with a fixed value of 100, are written to an object at offset 0x3c via
 *   dispatch_six_param_object_ops, and the computed interval is written via
 *   transform_and_store_value. Finally, it calls free_heap_if_flagged_1045c402 to finalize
 *   or release the local structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_four_values_and_interval(cls_10557ba8 *obj)

{
  uint val_a;
  uint val_b;
  uint val_c;
  uint val_d;
  uint32_t interval;
  uint8_t pair_buf[8];
  uint8_t *pair_ptr;

  pair_ptr = pair_buf;
  /* BUG (B-3): original passes (int)(obj - 0x10) as 1st arg, not a local address */
  copy_two_words_from_param2((int)pair_ptr, -0x7ffea510);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    interval = 5;
  }
  else {
    interval = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
  }
  val_a = return_first_word_1045c514((uint32_t *)0x80018058/*SDRAM*/);
  val_b = read_struct_field_at_offset_4((void *)0x80018058/*SDRAM*/);
  val_c = return_first_word_1045c514((uint32_t *)pair_ptr);
  val_d = read_struct_field_at_offset_4((void *)pair_ptr);
  *(uint16_t *)(pair_ptr + 2) = (uint16_t)val_d;
  *(uint16_t *)(pair_ptr + 6) = 100;
  dispatch_six_param_object_ops(&obj->field_0x3c, val_a & 0xffff, val_b & 0xffff,
                                val_c & 0xffff, *(uint16_t *)(pair_ptr + 2),
                                *(uint16_t *)(pair_ptr + 6));
  transform_and_store_value(&obj->field_0x3c, interval);
  /* BUG (B-3): original passes obj (param_1) as 1st arg, not the local buffer */
  free_heap_if_flagged_1045c402(pair_ptr, 2);
  return;
}
