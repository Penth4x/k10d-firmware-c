/* @k10d cls_105a8040_delete @ 0x104679d8
 * name: verified (structural evidence: stores vtable 0x105a8040 to *this; heap_free(this) under (param_2 & 1))
 * unit: 146_firmware_update (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8040 (vtable 0x105a8040): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8040 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void cls_105a8040_delete(cls_105a8040 *param_1, uint param_2)
{
  if (param_1 != (cls_105a8040 *)0x0) {
    FwUpdater *self = (FwUpdater *)param_1;

    self->vtable = 0x105a8040/*ROM*/;
    free_heap_if_flagged_10467326((void *)&self->cpucom_rx_ring, 2);
    free_heap_block_if_flagged_10467726((int)&self->fw_version, 2);
    heap_free_if_flagged(&self->model_info, 2);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
}
