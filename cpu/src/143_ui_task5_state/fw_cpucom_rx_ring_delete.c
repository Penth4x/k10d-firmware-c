/* @k10d fw_cpucom_rx_ring_delete @ 0x10467326
 * FwUpdater: cpucom_rx_ring dtor — heap_free if flagged.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fw_cpucom_rx_ring_delete(void *param_1, uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
}
