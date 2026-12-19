/* @k10d gui_container_handle_input @ 0x1049377c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object, then loops calling two other virtual methods until
 *   one returns non-zero.
 * summary:
 *   Stores param_2 into global uRam80010500. If a pointer at param_1+0x60 is valid and a
 *   virtual call (slot at offset 0xa4) returns 0, and a flag at param_1+100 is set, it
 *   enters a loop. The loop calls a virtual method (slot 0xd4) with the global value, calls
 *   gui_container_contains_child, and if that returns 0, exits with 0. Otherwise it calls another
 *   virtual method (slot 0x7c) and continues if that returns 0. Finally calls
 *   gui_container_set_focus and returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_container_handle_input(cls_105b4dac *raw_self, uint32_t input)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int result;
  int focused_obj;
  int vtbl_ptr;
  int call_result;

  result = 0;
  uRam80010500 = input;

  if ((self->focused_item != (GuiComponent **)0) &&
      (focused_obj = *(int *)self->focused_item, focused_obj != 0)) {
    vtbl_ptr = *(int *)(focused_obj + 0xc);
    {
      const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
      result = (int)vt[20].fn(vt[20].adj + focused_obj, input);
    }
    if ((result == 0) && (self->nav_enabled != 0)) {
      int candidate = *(int *)self->focused_item;
      do {
        vtbl_ptr = *(int *)(candidate + 0xc);
        {
          const vtbl_entry *vt2 = (const vtbl_entry *)vtbl_ptr;
          candidate = (int)vt2[26].fn(vt2[26].adj + candidate, uRam80010500);
        }
        call_result = gui_container_contains_child((uint32_t)raw_self, candidate);
        if (call_result == 0) {
          return 0;
        }
        vtbl_ptr = *(int *)(candidate + 0xc);
        {
          const vtbl_entry *vt3 = (const vtbl_entry *)vtbl_ptr;
          call_result = (int)vt3[15].fn(vt3[15].adj + candidate);
        }
      } while (call_result == 0);

      gui_container_set_focus((uint32_t)raw_self, candidate);
      result = 1;
    }
  }
  return result;
}
