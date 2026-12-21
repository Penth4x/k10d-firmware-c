/* @k10d compute_and_send_two_offsets_10375936 @ 0x10375936
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two values from objects, computes offsets relative to 0x260, and sends results
 *   via virtual calls.
 * summary:
 *   The function retrieves two objects via menu_item_register. It invokes virtual methods
 *   on these objects to populate local buffers. It then calls return_first_word_1045c514
 *   and get_second_word_of_struct to process these buffers, passing the results to
 *   alloc_two_word_pair_1045bc2e with a base value of 0x260. Finally, it copies the
 *   computed data into a temporary array and sends it via virtual calls on the original
 *   objects, followed by cleanup calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_offsets_10375936(cls_10558568 *menu_ctx)

{
  short this_adj;
  vtbl_entry *vtbl_slot3;
  int word_a;
  int word_b;
  uint32_t second_word;
  int obj_a;
  int obj_b;
  int vtbl_off_0x18;
  int vtbl_a;
  int vtbl_b;
  uint8_t send_buf[8];
  uint32_t buf_a[2];
  uint32_t buf_b[2];
  uint32_t buf_c[2];
  uint32_t buf_d[2];
  uint32_t pair_buf[9];

  obj_a = menu_item_register((int)menu_ctx,0x3020108);
  obj_b = menu_item_register((int)menu_ctx,0x3020109);

  /* vtbl[5] on obj_a: fill buf_a with this-adjusted self */
  vtbl_a = *(int *)(obj_a + 0xc);
  ((vtbl_entry *)vtbl_a)[5].fn(buf_a, ((vtbl_entry *)vtbl_a)[5].adj + obj_a);

  /* vtbl[5] on obj_b: fill buf_b with this-adjusted self */
  vtbl_b = *(int *)(obj_b + 0xc);
  ((vtbl_entry *)vtbl_b)[5].fn(buf_b, ((vtbl_entry *)vtbl_b)[5].adj + obj_b);

  vtbl_off_0x18 = 0x18;

  /* vtbl[3] on obj_a: fill buf_c */
  vtbl_a = *(int *)(obj_a + 0xc);
  ((vtbl_entry *)vtbl_a)[3].fn(buf_c, ((vtbl_entry *)vtbl_a)[3].adj + obj_a);

  /* vtbl[3] on obj_b (at offset 0x18 in vtable): fill buf_d */
  vtbl_slot3 = (vtbl_entry *)(*(int *)(obj_b + 0xc) + vtbl_off_0x18);
  (vtbl_slot3->fn)(buf_d, vtbl_slot3->adj + obj_b);

  word_a = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  word_b = gui_size_get_width((const GuiSize *)(const void *)buf_a);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_c);

  /* pair_buf[1] = (0x260 - word_a) - word_b, pair_buf[2] = second_word */
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), (0x260 - word_a) - word_b, second_word);

  word_a = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_d);

  /* pair_buf[3] = 0x260 - word_a, pair_buf[4] = second_word */
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 3), 0x260 - word_a, second_word);

  /* Copy pair_buf[1..2] (8 bytes) into send_buf, then vtbl[2] on obj_a */
  vtbl_a = *(int *)(obj_a + 0xc);
  this_adj = *(short *)(vtbl_a + 0x10);
  *(uint32_t *)(send_buf + 4) = pair_buf[2];
  *(uint32_t *)(send_buf + 0) = pair_buf[1];
  ((vtbl_entry *)vtbl_a)[2].fn(obj_a + this_adj, send_buf);
  gui_point_delete((GuiPoint *)(void *)send_buf, 2);

  /* Copy pair_buf[3..4] (8 bytes) into send_buf, then vtbl[2] on obj_b */
  vtbl_b = *(int *)(obj_b + 0xc);
  this_adj = *(short *)(vtbl_b + 0x10);
  *(uint32_t *)(send_buf + 4) = pair_buf[4];
  *(uint32_t *)(send_buf + 0) = pair_buf[3];
  ((vtbl_entry *)vtbl_b)[2].fn(obj_b + this_adj, send_buf);
  gui_point_delete((GuiPoint *)(void *)send_buf, 2);

  /* Free all allocated buffers */
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), 2);
  gui_point_delete((GuiPoint *)(void *)buf_d, 2);
  gui_point_delete((GuiPoint *)(void *)buf_c, 2);
  gui_size_delete((GuiSize *)(void *)buf_b, 2);
  gui_size_delete((GuiSize *)(void *)buf_a, 2);
}
