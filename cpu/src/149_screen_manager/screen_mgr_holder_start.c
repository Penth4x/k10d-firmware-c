/* @k10d screen_mgr_holder_start @ 0x1046bef0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 4 of the input object and invokes virtual slot 3 of
 *   the resulting object with argument 0.
 * summary:
 *   The function retrieves a pointer from the second field (offset 4) of the input object.
 *   If the pointer is non-null, it performs a virtual call to slot 3 (vtable offset 0x1c)
 *   of the pointed-to object, passing 0 as the first argument. The return value of the
 *   virtual call is returned to the caller; otherwise, 0 is returned. No specific camera
 *   subsystem behavior is evident from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

uint32_t screen_mgr_holder_start(cls_105a8c94 *raw_self)
{
  ScreenManagerHolder *self = (ScreenManagerHolder *)(void *)raw_self;
  uint32_t result;

  if (self->mgr == (ScreenManager *)0x0) {
    result = 0;
  } else {
    result = screen_mgr_invoke_slot3(self->mgr, 0);
  }
  return result;
}
