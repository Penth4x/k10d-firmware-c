/* ---------------------------------------------------------------------------
 * cpucom_ring.h — CpucomRing class (0x24 bytes, 20 methods)
 *
 * 2-slot x 9-byte ring buffer accumulating companion CPU 'A' switch records
 * and providing key-pressed / key-released / falling-edge detection for the
 * firmware updater (Units 144 + 145 + 146).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_RING_H
#define CPUCOM_RING_H

#include "frv_intrinsics.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct CpucomRing {
  uint8_t  slots[2][9];    /* +0x00: two 9-byte CPUCOM 'A' record slots   */
  uint8_t  _pad_12[2];     /* +0x12: padding                              */
  int      write_idx;      /* +0x14: next slot to write (wraps at 2)      */
  int      read_idx;       /* +0x18: next slot to read  (wraps at 2)      */
  int      prev_read_idx;  /* +0x1c: previous value of read_idx (no wrap) */
  uint8_t  armed;          /* +0x20: nonzero after first record stored    */
} CpucomRing;

_Static_assert(sizeof(CpucomRing) == 0x24, "CpucomRing size");
_Static_assert(offsetof(CpucomRing, slots) == 0x00, "CpucomRing.slots");
_Static_assert(offsetof(CpucomRing, _pad_12) == 0x12, "CpucomRing._pad_12");
_Static_assert(offsetof(CpucomRing, write_idx) == 0x14, "CpucomRing.write_idx");
_Static_assert(offsetof(CpucomRing, read_idx) == 0x18, "CpucomRing.read_idx");
_Static_assert(offsetof(CpucomRing, prev_read_idx) == 0x1c, "CpucomRing.prev_read_idx");
_Static_assert(offsetof(CpucomRing, armed) == 0x20, "CpucomRing.armed");

CpucomRing *fw_cpucom_rx_ring_init(CpucomRing *self);
void        fw_cpucom_rx_ring_delete(CpucomRing *self, uint flags);

bool        cpucom_ring_is_key_pressed(CpucomRing *self, int byte_idx, uint mask);
bool        cpucom_ring_is_key_released(CpucomRing *self, int byte_idx, uint8_t mask);
bool        cpucom_ring_is_key_just_pressed(CpucomRing *self, int byte_idx, uint8_t mask);
void        cpucom_ring_check_key0_pressed(CpucomRing *self);
void        cpucom_ring_check_key1_pressed(CpucomRing *self);
void        cpucom_ring_check_key2_pressed(CpucomRing *self);
void        cpucom_ring_check_key3_pressed(CpucomRing *self);
void        cpucom_ring_check_up_pressed(CpucomRing *self);
void        cpucom_ring_check_down_pressed(CpucomRing *self);
void        cpucom_ring_check_ok_pressed(CpucomRing *self);
void        cpucom_ring_check_key2_edge(CpucomRing *self);
void        cpucom_ring_check_key3_edge(CpucomRing *self);
uint32_t    cpucom_ring_test_up_edge(CpucomRing *self);
uint32_t    cpucom_ring_test_down_edge(CpucomRing *self);
uint32_t    cpucom_ring_test_ok_edge(CpucomRing *self);

uint32_t    cpucom_ring_test_cancel_key(CpucomRing *self);
int         cpucom_ring_push(CpucomRing *self, const void *src, uint32_t tag, int len);
void        cpucom_ring_advance(CpucomRing *self);

#endif /* CPUCOM_RING_H */
