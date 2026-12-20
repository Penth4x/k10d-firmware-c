/* @k10d screen_mgr_holder_delete @ 0x1046bfb0
 * name: verified (structural evidence: stores vtable 0x105a8c94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8c94 (vtable 0x105a8c94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8c94 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager_holder.h"

void screen_mgr_holder_delete(cls_105a8c94 *param_1,uint param_2)

{
  if (param_1 != (cls_105a8c94 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a8c94/*ROM*/;
    screen_mgr_holder_destroy((ScreenManagerHolder *)(void *)param_1);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
