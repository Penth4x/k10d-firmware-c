/* @k10d screen_mgr_holder_destroy @ 0x1046bf18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Destroys the object stored in the class's second member slot and nulls the pointer.
 * summary:
 *   Reads the pointer at offset 4 of the object. If non-null, it invokes virtual slot 4
 *   (offset 0x24) on that object, then re-reads the pointer and, if still non-null, invokes
 *   virtual slot 1 (offset 0xc) with argument 3. Finally it writes 0 to the pointer at
 *   offset 4. This is virtual slot 4 of cls_105a8c94 and is called by the class's deleting
 *   destructor.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void screen_mgr_holder_destroy(cls_105a8c94 *raw_self)
{
  ScreenManagerHolder *self = (ScreenManagerHolder *)(void *)raw_self;

  if (self->mgr != (ScreenManager *)0x0) {
    screen_mgr_invoke_slot4(self->mgr);
    if (self->mgr != (ScreenManager *)0x0) {
      screen_mgr_invoke_slot1_special(self->mgr, 3);
    }
  }
  self->mgr = (ScreenManager *)0x0;
}
