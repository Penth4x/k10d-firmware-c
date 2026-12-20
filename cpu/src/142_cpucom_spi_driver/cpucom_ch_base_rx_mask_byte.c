/* @k10d cpucom_ch_base_rx_mask_byte @ 0x10464e3a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a byte from a buffer at an offset, applying a bitmask, while calling lock/unlock
 *   helpers.
 * summary:
 *   The function calls cpucom_ch_base_lock_rx (likely a lock or acquire operation)
 *   on the object in param_1. It checks if the pointer at offset 8 of the object is NULL;
 *   if so, it returns 0. Otherwise, it reads the byte at (pointer + param_2), ANDs it with
 *   param_3, and returns the result. It finally calls cpucom_ch_base_unlock_rx
 *   (likely an unlock or release operation). Given the module is cpucom_spi_driver, this
 *   likely reads a byte from a SPI transaction buffer or status register with
 *   synchronization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

byte cpucom_ch_base_rx_mask_byte(void *param_1,int param_2,byte param_3)

{
  cpucom_ch_base_lock_rx(param_1);
  if (*(int *)((int)param_1 + 8) == 0) {
    param_3 = 0;
  }
  else {
    param_3 = *(byte *)(*(int *)((int)param_1 + 8) + param_2) & param_3;
  }
  cpucom_ch_base_unlock_rx(param_1);
  return param_3;
}
