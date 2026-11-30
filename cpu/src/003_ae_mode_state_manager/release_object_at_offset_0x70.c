/* @k10d release_object_at_offset_0x70 @ 0x10363ef8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on the object stored at offset 0x70, then passes that object to
 *   a helper with flag 1.
 * summary:
 *   First calls call_helper_on_struct_field_1036c46c with no arguments. Reads a pointer
 *   from param_1+0x70; if non-null, invokes virtual slot 13 (offset 0x6c) on that object
 *   using the Cfront this-adjustment idiom, then calls call_helper_on_struct_field_1036c41a
 *   with param_1, the same object pointer, and the integer 1. Likely a cleanup or release
 *   routine for a sub-object held by the parent structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void release_object_at_offset_0x70(void *obj)

{
  void *sub_obj;

  call_helper_on_struct_field_1036c46c();
  sub_obj = *(void **)((int)obj + 0x70);
  if (sub_obj != (void *)0x0) {
    /* Cfront vtable dispatch: entry 13 at vtable+0x68, 16-bit signed this-adjustment */
    vtbl_entry *vt = (vtbl_entry *)*(void **)sub_obj;
    vt[13].fn((int)vt[13].adj + (int)sub_obj);
    /* original reloads obj+0x70 for the 2nd arg (separate word load, not CSE'd across the call) */
    call_helper_on_struct_field_1036c41a(obj, *(void **)((int)obj + 0x70), 1);
  }
  return;
}
