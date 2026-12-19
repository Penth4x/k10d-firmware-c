/* ---------------------------------------------------------------------------
 * cpucom_ring.h — CpucomRing class (0x24 bytes, 5 methods)
 *
 * 2-slot x 9-byte ring buffer accumulating companion CPU 'A' switch records
 * before forwarding them to the firmware updater / main CPU.
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_RING_H
#define CPUCOM_RING_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomRing {
  uint8_t  slots[2][9];    /* +0x00: two 9-byte CPUCOM 'A' record slots   */
  uint8_t  _pad_12[2];     /* +0x12: padding                              */
  int      write_idx;      /* +0x14: next slot to write (wraps at 2)      */
  int      read_idx;       /* +0x18: next slot to read  (wraps at 2)      */
  int      prev_read_idx;  /* +0x1c: previous value of read_idx (no wrap) */
  uint8_t  armed;          /* +0x20: nonzero after first record stored    */
} CpucomRing;

typedef char _cpucomring_size_check[(sizeof(CpucomRing) == 0x24) ? 1 : -1];
typedef char _cpucomring_off_slots_check[(offsetof(CpucomRing, slots) == 0x00) ? 1 : -1];
typedef char _cpucomring_off_pad_check[(offsetof(CpucomRing, _pad_12) == 0x12) ? 1 : -1];
typedef char _cpucomring_off_widx_check[(offsetof(CpucomRing, write_idx) == 0x14) ? 1 : -1];
typedef char _cpucomring_off_ridx_check[(offsetof(CpucomRing, read_idx) == 0x18) ? 1 : -1];
typedef char _cpucomring_off_prevread_check[(offsetof(CpucomRing, prev_read_idx) == 0x1c) ? 1 : -1];
typedef char _cpucomring_off_armed_check[(offsetof(CpucomRing, armed) == 0x20) ? 1 : -1];

CpucomRing *fw_cpucom_rx_ring_init(CpucomRing *self);
void        fw_cpucom_rx_ring_delete(CpucomRing *self, uint flags);
uint32_t    cpucom_ring_test_cancel_key(CpucomRing *self);
int         cpucom_ring_push(CpucomRing *self, const void *src, uint32_t tag, int len);
void        cpucom_ring_advance(CpucomRing *self);

#endif /* CPUCOM_RING_H */
