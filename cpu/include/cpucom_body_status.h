/* ---------------------------------------------------------------------------
 * cpucom_body_status.h — CpucomBodyStatus (DAT_105a6d8c, 0x1c B, 10 methods)
 *
 * Companion CPUCOM Packet 'B' (Body Status, 23-byte payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_BODY_STATUS_H
#define CPUCOM_BODY_STATUS_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomBodyStatus {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6d8c */
  uint8_t           data[23];      /* +0x04: packet payload (23 bytes) */
  uint8_t           _pad[1];
} CpucomBodyStatus;

typedef char _cpucom_body_status_size_check[(sizeof(CpucomBodyStatus) == 0x1c) ? 1 : -1];
typedef char _cpucom_body_status_off_data_check[(offsetof(CpucomBodyStatus, data) == 0x04) ? 1 : -1];

CpucomBodyStatus *cpucom_body_status_new(CpucomBodyStatus *self);
uint32_t cpucom_body_status_delete(CpucomBodyStatus *self, uint flags);
int      cpucom_body_status_get_field(CpucomBodyStatus *self, int field_idx);
uint32_t cpucom_body_status_has_field(CpucomBodyStatus *self, int field_idx);
uint8_t  cpucom_body_status_get_mode(CpucomBodyStatus *self);
void     cpucom_body_status_copy_out(CpucomBodyStatus *self, void *dst);
uint8_t *cpucom_body_status_data_ptr(CpucomBodyStatus *self);
uint8_t  cpucom_body_status_mask_byte(CpucomBodyStatus *self, int offset, uint8_t mask);
bool     cpucom_body_status_test_bits(CpucomBodyStatus *self, int offset, uint8_t mask);
void     cpucom_body_status_copy_in(CpucomBodyStatus *self, const void *src);

#endif /* CPUCOM_BODY_STATUS_H */
