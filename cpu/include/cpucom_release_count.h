/* ---------------------------------------------------------------------------
 * cpucom_release_count.h — CpucomReleaseCount (DAT_105a6e64, 0x08 B, 10 methods)
 *
 * Companion CPUCOM Packet 'R' (RELEASE COUNT, 4-byte shutter count)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_RELEASE_COUNT_H
#define CPUCOM_RELEASE_COUNT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomReleaseCount {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6e64 */
  uint8_t           data[4];      /* +0x04: packet payload (4 bytes) */
} CpucomReleaseCount;

typedef char _cpucom_release_count_size_check[(sizeof(CpucomReleaseCount) == 0x08) ? 1 : -1];
typedef char _cpucom_release_count_off_data_check[(offsetof(CpucomReleaseCount, data) == 0x04) ? 1 : -1];

CpucomReleaseCount *cpucom_release_count_new(CpucomReleaseCount *self);
void     cpucom_release_count_delete(CpucomReleaseCount *self, uint flags);
uint     cpucom_release_count_get_field(CpucomReleaseCount *self);
uint32_t cpucom_release_count_has_field(CpucomReleaseCount *self);
uint32_t cpucom_release_count_get_value(CpucomReleaseCount *self);
void     cpucom_release_count_copy_out(CpucomReleaseCount *self, void *dst);
uint8_t *cpucom_release_count_data_ptr(CpucomReleaseCount *self);
uint8_t  cpucom_release_count_mask_byte(CpucomReleaseCount *self, int offset, uint8_t mask);
bool     cpucom_release_count_test_bits(CpucomReleaseCount *self, int offset, uint8_t mask);
void     cpucom_release_count_copy_in(CpucomReleaseCount *self, const void *src);

#endif /* CPUCOM_RELEASE_COUNT_H */
