/* @k10d gui_factory_build_custom_leaf @ 0x1049600e
 * name: verified (structural evidence: heap_alloc(0x48); cls_105c136c_new; vt[2] with *(short*)(vt+0x10) adj)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a custom leaf component: allocates a 0x48-byte object, constructs it, and
 *   initializes its drawable (slot 2 with non-standard adj) and three fields.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_build_custom_leaf(void *desc, uint32_t field_val, void *pos_x, void *pos_y)
{
  short adj_offset;
  cls_105c136c *leaf_obj;
  void *pair_result;
  void *drawable_vtbl;
  uint32_t pair_buf[2];

  leaf_obj = (cls_105c136c *)heap_alloc((void *)0x48);
  if (leaf_obj != (cls_105c136c *)0x0) {
    cls_105c136c_new(leaf_obj);
    drawable_vtbl = (void *)(uintptr_t)(((GuiComponent *)(void *)leaf_obj)->vtable);
    adj_offset = *(short *)((char*)drawable_vtbl + 0x10);
    pair_result = alloc_two_word_pair_1045bc2e((uint32_t *)(pair_buf), (uint32_t)(pos_x), (uint32_t)(pos_y));
    {
      vtbl_entry *vt = (vtbl_entry *)drawable_vtbl;
      vt[2].fn((int)leaf_obj + (int)adj_offset, pair_result);
    }
    free_heap_block_if_flagged_1045bc54(pair_buf, 2);
    init_struct_and_set_flag((int)(leaf_obj), (uint16_t)(field_val));
    set_flag_and_call_helper_104e7640((int)(leaf_obj), (uint16_t)(0));
    invoke_virtual_slot_23((int)(leaf_obj), (uint32_t)(8));
  }
  return (int)leaf_obj;
}
