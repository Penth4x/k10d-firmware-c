/* @k10d ui_screen_mgr_invalidate @ 0x10492a1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 3 of an object returned by ui_event_task_get_instance,
 *   passing 0 as the argument.
 * summary:
 *   The function obtains a pointer to an object via
 *   ui_event_task_get_instance. It then performs a virtual call to slot 3
 *   (offset 0x1c) of that object's vtable, applying the this-adjustment from offset 0x18
 *   and passing 0 as the first argument. The specific role of the object or the virtual
 *   method is not determinable from the provided pseudocode and unknown callee.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ui_screen_mgr_invalidate(void)

{
  int *piVar1;
  
  piVar1 = (int *)ui_event_task_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  return;
}
