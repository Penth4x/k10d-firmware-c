/* @k10d screen_mgr_delete @ 0x1046b524
 * name: verified (structural evidence: stores vtable 0x105a8b34 to *this; heap_free(this) under (arg2 & 1))
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8b34 (vtable 0x105a8b34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8b34 to *this; heap_free(this) under (arg2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void screen_mgr_delete(cls_105a8b34 *raw_self, uint flags)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  uint32_t auStack_18[2];
  uint32_t *uptr1 = (uint32_t *)auStack_18;

  if (raw_self != (cls_105a8b34 *)0x0) {
    self->vtable = 0x105a8b34u;
    self->observer_vtable = 0x105a8b74u;
    self->task_vtable = 0x105a8b94u;
    cls_105a2af8_delete((cls_105a2af8 *)self->wake_flg, 2);
    cls_105a2be0_delete((cls_105a2be0 *)self->lock_sem, 2);
    *uptr1 = 0;
    uptr1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_114, 0x2, 0x4c, (void *)cls_105a6cfc_delete, 0);
    *uptr1 = 0;
    uptr1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_dc, 0x2, 0x1c, (void *)cls_105a6d8c_delete, 0);
    *uptr1 = 0;
    uptr1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_bc, 0x2, 0x10, (void *)cls_105a705c_delete, 0);
    cls_105a8a1c_delete((cls_105a8a1c *)self->key_record, 2);
    cls_105a2c1c_delete((cls_105a2c1c *)self->task_obj, 0);
    reset_vtable_and_free_if_owned_10428142((cls_1059e458 *)(void *)&self->observer_vtable, 0);
    reset_vtable_and_free_if_flagged_10428264((cls_1059e4e0 *)(void *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
