/* @k10d gui_container_on_exit @ 0x10493672
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of objects and invokes virtual destructors or cleanup methods on
 *   each entry.
 * summary:
 *   The function retrieves a context pointer via get_or_init_sram_block_10409fec and calls
 *   a helper at 0x1040a01e. It then calls dispatch_object_event_and_notify on the input
 *   object. It iterates through a list of pointers stored at offset 0x48 in the input
 *   object, calling virtual methods at offsets 0x54, 0xc4, and 0xbc on each entry's vtable
 *   (located at offset 0xc of the entry). Finally, it calls a helper at 0x1040a020 with the
 *   context pointer. The pattern of calling multiple virtual slots on list elements
 *   suggests a cleanup or destruction sequence for a collection of objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_container_on_exit(cls_105b44b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  uint32_t sram_block;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a01e(sram_block, self->base.base.component_id);
  dispatch_object_event_and_notify((cls_105b48dc *)raw_self);

  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        vt[10].fn(child_obj + (int)vt[10].adj);
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }

  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        vt[24].fn(child_obj + (int)vt[24].adj);
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }

  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        vt[23].fn(child_obj + (int)vt[23].adj);
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }

  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a020(sram_block, self->base.base.component_id);
}
