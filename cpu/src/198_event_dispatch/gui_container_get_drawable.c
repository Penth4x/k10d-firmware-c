/* @k10d gui_container_get_drawable @ 0x104939d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if a preceding check returns zero and the object's
 *   first field is non-zero.
 * summary:
 *   Invokes an unnamed function at 0x10493dac; if it returns 0, retrieves a pointer via
 *   gui_container_find_default_focus. If the first integer of that pointer is non-zero, it performs
 *   a virtual call using the vtable pointer at offset 0xc, specifically invoking the
 *   function at vtable offset 0x94 with a this-adjustment from offset 0x90. Returns the
 *   result of the initial check or the virtual call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_container_get_drawable(cls_105b4dac *raw_self)
{
  int result;
  int focused_ptr;
  int focused_obj;
  int vtbl_ptr;

  result = gui_component_get_drawable((uint32_t *)raw_self);
  if (result == 0) {
    focused_ptr = (int)(uintptr_t)gui_container_find_default_focus((uint32_t)raw_self);
    if (focused_ptr != 0) {
      focused_obj = *(int *)focused_ptr;
      if (focused_obj != 0) {
        vtbl_ptr = *(int *)(focused_obj + 0xc);
        {
          const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
          result = (int)vt[18].fn(vt[18].adj + focused_obj);
        }
      }
    }
  }
  return result;
}
