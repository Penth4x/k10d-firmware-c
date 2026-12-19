/* @k10d fw_cpucom_rx_ring_delete @ 0x10467326
 * FwUpdater: cpucom_rx_ring dtor — heap_free if flagged.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fw_cpucom_rx_ring_delete(void *raw_self, uint arg2)

{
  if ((raw_self != 0) && ((arg2 & 1) != 0)) {
    heap_free((void *)raw_self);
  }
}
