/* @k10d screen_mgr_reset_refs @ 0x1046b69a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Releases three object references stored at offsets 0x68-0x70 and sets a flag at 0x74.
 * summary:
 *   The function calls clear_flag2_with_notify on the pointers stored at offsets 0x68,
 *   0x6c, and 0x70 of the object. It then writes the value 1 to the byte at offset 0x74 and
 *   returns 1. As virtual slot 3 of cls_105a8b34, it likely performs cleanup or
 *   finalization of three associated resources.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

uint32_t screen_mgr_reset_refs(void *raw_self)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;

  clear_flag2_with_notify(self->refs[0]);
  clear_flag2_with_notify(self->refs[1]);
  clear_flag2_with_notify(self->refs[2]);
  self->active_flag = 1;
  return 1;
}
