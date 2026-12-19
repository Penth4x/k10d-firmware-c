/* @k10d gui_factory_new_popup_with_preview @ 0x10495e7c
 * name: verified (structural evidence: copies 16B rect + 8B preview; gui_popup_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructs a GuiPopupWindow with preview: copies the bounding rect and preview
 *   position, then calls the popup constructor.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_popup.h"

int gui_factory_new_popup_with_preview(void *desc, void *rect_src, uint32_t flags, void *preview_src)
{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint32_t auStack_20[6];
    uint8_t _pad_1c[8];
  } _frm;
  int popup_ret;
  int copy_idx;

  copy_idx = 0x10;
  do {
    int next_idx = copy_idx + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + copy_idx) = *(uint32_t *)(next_idx + (int)rect_src);
    copy_idx = next_idx;
  } while (copy_idx != 0);
  copy_idx = 8;
  do {
    int next_idx = copy_idx + -4;
    *(uint32_t *)((int)_frm.auStack_20 + copy_idx + 0xc) = *(uint32_t *)(next_idx + (int)preview_src);
    copy_idx = next_idx;
  } while (copy_idx != 0);
  popup_ret = (int)(uintptr_t)gui_popup_new((GuiPopupWindow *)0x0, _frm.auStack_20, (uint8_t)flags, _frm.auStack_20 + 4);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_20 + 4, 2);
  destroy_text_widget(_frm.auStack_20, 2);
  return popup_ret;
}
