/* @k10d gui_factory_build_glyph_label @ 0x10495f96
 * name: verified (structural evidence: heap_alloc(0x40); cls_105b43cc_new; vt[2] with *(short*)(vt+0x10) adj; glyph_draw)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a glyph label component: allocates a 0x40-byte object, constructs it, and
 *   initializes its drawable (slot 2 with non-standard adj) and string content.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_build_glyph_label(void *desc, byte *glyph_string, void *pos_x, void *pos_y)
{
  short adj_offset;
  cls_105b43cc *label_obj;
  void *pair_result;
  void *drawable_vtbl;
  uint32_t pair_buf[2];

  label_obj = (cls_105b43cc *)heap_alloc((void *)0x40);
  if (label_obj != (cls_105b43cc *)0x0) {
    cls_105b43cc_new(label_obj);
    drawable_vtbl = (void *)(uintptr_t)(((GuiComponent *)(void *)label_obj)->vtable);
    adj_offset = *(short *)((char*)drawable_vtbl + 0x10);
    pair_result = alloc_two_word_pair_1045bc2e((uint32_t *)(pair_buf), (uint32_t)(pos_x), (uint32_t)(pos_y));
    {
      vtbl_entry *vt = (vtbl_entry *)drawable_vtbl;
      vt[2].fn((int)label_obj + (int)adj_offset, pair_result);
    }
    free_heap_block_if_flagged_1045bc54(pair_buf, 2);
    glyph_draw(label_obj, glyph_string);
  }
  return (int)label_obj;
}
