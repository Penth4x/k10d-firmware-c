/* @k10d compute_and_send_two_channel_values_10387d3a @ 0x10387d3a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two values from objects, computes derived metrics, and sends 8-byte payloads
 *   to both objects.
 * summary:
 *   The function retrieves two object pointers via menu_item_register. It invokes virtual
 *   methods on both objects to populate local buffers, then uses return_first_word_1045c514
 *   and get_second_word_of_struct to calculate values stored in auStack_2c. These values
 *   are copied into auStack_50 and sent to the objects via virtual calls at offset 0x14.
 *   Finally, it releases the local buffers using free_heap_block_if_flagged_1045bc54 and
 *   free_heap_if_flagged_1045c402. The specific camera subsystem (e.g., AE, AF) is not
 *   identifiable from the generic object manipulation and unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_channel_values_10387d3a(cls_105595a8 *obj_a)

{
  short this_adj;
  vtbl_entry *vtbl_b;
  int tmp_val;
  int tmp_val2;
  uint32_t second_word;
  uint8_t payload_buf[8];
  uint32_t buf_a[2];
  uint32_t buf_b[2];
  uint32_t buf_a2[2];
  uint32_t buf_b2[2];
  uint32_t pair_buf[9];
  int obj_a_ptr;
  int obj_b_ptr;
  int offset_0x18;

  obj_a_ptr = menu_item_register((int)obj_a,0x30e000e);
  obj_b_ptr = menu_item_register((int)obj_a,0x30e000f);

  /* vtable entry[5] on obj_a: fill buf_a */
  (((vtbl_entry *)(*(int *)(obj_a_ptr + 0xc)))[5].fn)(
      buf_a,
      ((vtbl_entry *)(*(int *)(obj_a_ptr + 0xc)))[5].adj + obj_a_ptr);

  /* vtable entry[5] on obj_b: fill buf_b */
  (((vtbl_entry *)(*(int *)(obj_b_ptr + 0xc)))[5].fn)(
      buf_b,
      ((vtbl_entry *)(*(int *)(obj_b_ptr + 0xc)))[5].adj + obj_b_ptr);

  offset_0x18 = 0x18;

  /* vtable entry[3] on obj_a: fill buf_a2 */
  (((vtbl_entry *)(*(int *)(obj_a_ptr + 0xc)))[3].fn)(
      buf_a2,
      ((vtbl_entry *)(*(int *)(obj_a_ptr + 0xc)))[3].adj + obj_a_ptr);

  /* vtable entry[3] on obj_b (via offset 0x18): fill buf_b2 */
  vtbl_b = (vtbl_entry *)(*(int *)(obj_b_ptr + 0xc) + offset_0x18);
  (vtbl_b->fn)(buf_b2, vtbl_b->adj + obj_b_ptr);

  tmp_val = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  tmp_val2 = gui_size_get_width((const GuiSize *)(const void *)buf_a);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_a2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(&pair_buf[1]), (0x260 - tmp_val) - tmp_val2, second_word);

  tmp_val = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_b2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(&pair_buf[3]), 0x260 - tmp_val, second_word);

  /* Copy pair_buf[1..2] into payload_buf, dispatch vtable entry[2] on obj_a */
  {
    int vtbl_a = *(int *)(obj_a_ptr + 0xc);
    this_adj = *(short *)(vtbl_a + 0x10);
    *(uint32_t *)(payload_buf + 4) = pair_buf[2];
    *(uint32_t *)(payload_buf + 0) = pair_buf[1];
    (((vtbl_entry *)(vtbl_a))[2].fn)(obj_a_ptr + this_adj, payload_buf);
    gui_point_delete((GuiPoint *)(void *)payload_buf, 2);
  }

  /* Copy pair_buf[3..4] into payload_buf, dispatch vtable entry[2] on obj_b */
  {
    int vtbl_b2 = *(int *)(obj_b_ptr + 0xc);
    this_adj = *(short *)(vtbl_b2 + 0x10);
    *(uint32_t *)(payload_buf + 4) = pair_buf[4];
    *(uint32_t *)(payload_buf + 0) = pair_buf[3];
    (((vtbl_entry *)(vtbl_b2))[2].fn)(this_adj + obj_b_ptr, payload_buf);
    gui_point_delete((GuiPoint *)(void *)payload_buf, 2);
  }

  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(&pair_buf[3]), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(&pair_buf[1]), 2);
  gui_point_delete((GuiPoint *)(void *)buf_b2, 2);
  gui_point_delete((GuiPoint *)(void *)buf_a2, 2);
  gui_size_delete((GuiSize *)(void *)buf_b, 2);
  gui_size_delete((GuiSize *)(void *)buf_a, 2);
}
