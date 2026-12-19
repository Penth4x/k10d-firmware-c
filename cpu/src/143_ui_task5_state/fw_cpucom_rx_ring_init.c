/* @k10d fw_cpucom_rx_ring_init @ 0x104672d8
 * FwUpdater: cpucom_rx_ring ctor — zero 18-byte 2x3x3 matrix + 3 u32s + 1 byte.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fw_cpucom_rx_ring_init(void *raw_self)

{
  uint8_t *buf;
  uint32_t *words;
  int i;

  if ((raw_self != 0) || (raw_self = (void *)heap_alloc((void *)0x24), raw_self != 0)) {
    buf = (uint8_t *)(uintptr_t)raw_self;
    words = (uint32_t *)((uintptr_t)raw_self + 0x14);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    buf[0x20] = 0;
    for (i = 0; i < 0x12; i += 3) {
      buf[i] = 0;
      buf[i + 1] = 0;
      buf[i + 2] = 0;
    }
  }
}
