/* @k10d gui_factory_build_popup @ 0x10495df2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Copies 16 bytes from param_2 into a local buffer, initializes it, and passes it to a
 *   helper function.
 * summary:
 *   The function initializes a local structure via alloc_and_zero_two_words_1045bc0e and
 *   store_two_words_to_memory. It then copies 16 bytes from param_2 into the local buffer
 *   using a loop. It calls gui_factory_new_popup_with_preview with param_1 and the buffer,
 *   followed by cleanup calls to free_heap_block_if_flagged_1045bc54 and
 *   destroy_text_widget. The return value of gui_factory_new_popup_with_preview is returned.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_popup(void *param_1,void *param_2)

{
  int iVar1;
  int k;
  uint32_t auStack_28 [4];         /* stock SP-0x28: the 16-byte copy of param_2 */
  uint32_t pair_18 [2];            /* stock SP-0x18..SP-0x10: copy of pair_10 */
  uint32_t pair_10 [2];            /* stock SP-0x10..SP-0x8 */

  alloc_and_zero_two_words_1045bc0e(pair_10);
  store_two_words_to_memory(pair_10,0,0);
  for (k = 3; k >= 0; k--) {
    auStack_28[k] = ((uint32_t *)param_2)[k];
  }
  pair_18[1] = pair_10[1];
  pair_18[0] = pair_10[0];
  iVar1 = gui_factory_new_popup_with_preview(param_1,auStack_28,0,pair_18);
  free_heap_block_if_flagged_1045bc54(pair_18,2);
  destroy_text_widget(auStack_28,2);
  free_heap_block_if_flagged_1045bc54(pair_10,2);
  return iVar1;
}
