/* @k10d gui_factory_build_frame_rect @ 0x10495c5c
 * name: verified (structural evidence: heap_alloc(0x10); cls_105d67fc_new; vt[2] with *(short*)(vt+0x10) adj; gui_rect_set_size)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a frame rect component: allocates a 16-byte object, constructs it, and
 *   initializes its drawable (slot 2 with non-standard adj) and size.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_build_frame_rect(void *desc, void *pos_x, void *pos_y, void *width, ushort height)
{
  short adj_offset;
  cls_105d67fc *frame_obj;
  void *pair_result;
  void *drawable_vtbl;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;

  frame_obj = (cls_105d67fc *)heap_alloc((void *)0x10);
  if (frame_obj != (cls_105d67fc *)0x0) {
    cls_105d67fc_new(frame_obj);
    drawable_vtbl = (void *)(uintptr_t)(((GuiComponent *)(void *)frame_obj)->vtable);
    adj_offset = *(short *)((char *)drawable_vtbl + 0x10);
    pair_result = alloc_two_word_pair_1045bc2e((uint32_t *)(frame_.auStack_18), (uint32_t)(pos_x), (uint32_t)(pos_y));
    {
      vtbl_entry *vt = (vtbl_entry *)drawable_vtbl;
      vt[2].fn((int)frame_obj + (int)adj_offset, pair_result);
    }
    free_heap_block_if_flagged_1045bc54(frame_.auStack_18, 2);
    pair_result = alloc_two_word_pair_1045c3dc((uint32_t *)(frame_.auStack_10), (uint32_t)(width), (uint32_t)((uint)height));
    gui_rect_set_size((uint32_t *)(frame_obj), (uint32_t *)(pair_result));
    free_heap_if_flagged_1045c402(frame_.auStack_10, 2);
  }
  return (int)frame_obj;
}
