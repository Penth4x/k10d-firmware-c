/* ---------------------------------------------------------------------------
 * cpucom_sr_status.h — CpucomSrStatus (cls_105a70a4, 0x08 B, 9 methods)
 *
 * Companion CPUCOM Packet 'Y' (Shake Reduction Status, 4-byte masked payload, table 0x105a69c4)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_SR_STATUS_H
#define CPUCOM_SR_STATUS_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomSrStatus {
  const vtbl_entry *vtable;          /* +0x00: cls_105a70a4 */
  uint8_t           data[4];      /* +0x04: packet payload (4 bytes) */
} CpucomSrStatus;

typedef char _cpucom_sr_status_size_check[(sizeof(CpucomSrStatus) == 0x08) ? 1 : -1];
typedef char _cpucom_sr_status_off_data_check[(offsetof(CpucomSrStatus, data) == 0x04) ? 1 : -1];

CpucomSrStatus *cpucom_sr_status_new(CpucomSrStatus *self);
void     cpucom_sr_status_delete(CpucomSrStatus *self, uint flags);
uint8_t  cpucom_sr_status_get_field(CpucomSrStatus *self, int field_idx);
bool     cpucom_sr_status_has_field(CpucomSrStatus *self, int field_idx);
void     cpucom_sr_status_copy_out(CpucomSrStatus *self, void *dst);
uint8_t *cpucom_sr_status_data_ptr(CpucomSrStatus *self);
uint8_t  cpucom_sr_status_mask_byte(CpucomSrStatus *self, int offset, uint8_t mask);
bool     cpucom_sr_status_test_bits(CpucomSrStatus *self, int offset, uint8_t mask);
void     cpucom_sr_status_copy_in(CpucomSrStatus *self, const void *src);

#endif /* CPUCOM_SR_STATUS_H */
