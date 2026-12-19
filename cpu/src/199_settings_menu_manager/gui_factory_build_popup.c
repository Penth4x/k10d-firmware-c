/* @k10d gui_factory_build_popup @ 0x10495df2
 * name: verified (structural evidence: copies 16B rect; gui_factory_new_popup_with_preview)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a popup component: copies the 16-byte bounding rect, then constructs the
 *   popup with preview.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_popup(void *desc, void *rect_src)
{
  int popup_ret;
  int copy_idx;
  uint32_t rect_copy[4];         /* stock SP-0x28: the 16-byte copy of rect_src */
  uint32_t pair_18 [2];            /* stock SP-0x18..SP-0x10: copy of pair_10 */
  uint32_t pair_10 [2];            /* stock SP-0x10..SP-0x8 */

  alloc_and_zero_two_words_1045bc0e(pair_10);
  store_two_words_to_memory(pair_10,0,0);
  for (copy_idx = 3; copy_idx >= 0; copy_idx--) {
    rect_copy[copy_idx] = ((uint32_t *)rect_src)[copy_idx];
  }
  pair_18[1] = pair_10[1];
  pair_18[0] = pair_10[0];
  popup_ret = gui_factory_new_popup_with_preview(desc, rect_copy, 0, pair_18);
  free_heap_block_if_flagged_1045bc54(pair_18, 2);
  destroy_text_widget(rect_copy, 2);
  free_heap_block_if_flagged_1045bc54(pair_10, 2);
  return popup_ret;
}
