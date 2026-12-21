/* @k10d init_object_with_hash_and_flag @ 0x104e7598
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by computing a hash from its fields, storing a derived value, and
 *   setting a status flag.
 * summary:
 *   The function reads a value from offset 0x40 of the object, multiplies it by param_2,
 *   and passes the result to compute_lens_fw_crc32. It then calls multiply_two_floats with
 *   specific constants and normalize_fixed_point_value_105448ac to compute a value. This
 *   value is used with another field read from offset 0x40 to call
 *   alloc_two_word_pair_1045c3dc, which returns a value stored via gui_rect_set_size
 *   at offset 0x20. Finally, it sets byte offset 9 to 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_rect.h"

void init_object_with_hash_and_flag(void *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint64_t d1, d2;
  uint32_t auStack_10 [2];
  
  iVar1 = gui_size_get_width((const GuiSize *)(const void *)((int)param_1 + 0x40));
  d1 = compute_lens_fw_crc32(iVar1 * param_2);
  d2 = (uint64_t)multiply_two_floats((uint)(d1 >> 32),(uint)d1,0x3f847ae1,0x47ae147b);
  iVar1 = normalize_fixed_point_value_105448ac((uint)(d2 >> 32),(uint)d2);
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)((int)param_1 + 0x40));
  uVar2 = (uintptr_t)((void *)gui_size_new((GuiSize *)(void *)auStack_10, iVar1, uVar2));
  gui_rect_set_size((GuiRect *)(void *)(((int)param_1 + 0x20)),(uint32_t *)(uVar2));
  gui_size_delete((GuiSize *)(void *)auStack_10, 2);
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}
