/* @k10d fw_updater_delete @ 0x104679d8
 * name: verified (ROM-verified: FW updater destructor, vtable 0x105a8040)
 * unit: 146_firmware_update
 * purpose:
 *   Deleting destructor of class cls_105a8040 (FW updater).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void fw_updater_delete(cls_105a8040 *raw_self, uint arg2)
{
  if (raw_self != (cls_105a8040 *)0x0) {
    FwUpdater *self = (FwUpdater *)raw_self;

    self->vtable = 0x105a8040/*ROM*/;
    fw_cpucom_rx_ring_delete((void *)&self->cpucom_rx_ring, 2);
    free_heap_block_if_flagged_10467726((int)&self->fw_version, 2);
    heap_free_if_flagged(&self->model_info, 2);
    reset_vtable_and_free_if_flagged_10428264(&raw_self->base_1059e4e0, 0);
    if ((arg2 & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
