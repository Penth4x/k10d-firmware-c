/* ---------------------------------------------------------------------------
 * cpucom_af_info.h — CpucomAfInfo (DAT_105a6b04, 0x10 B, 9 methods)
 *
 * Companion CPUCOM Packet 'D' (AF INFO, 12-byte payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_AF_INFO_H
#define CPUCOM_AF_INFO_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomAfInfo {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6b04 */
  uint8_t           data[12];      /* +0x04: packet payload (12 bytes) */
} CpucomAfInfo;

typedef char _cpucom_af_info_size_check[(sizeof(CpucomAfInfo) == 0x10) ? 1 : -1];
typedef char _cpucom_af_info_off_data_check[(offsetof(CpucomAfInfo, data) == 0x04) ? 1 : -1];

CpucomAfInfo *cpucom_af_info_new(CpucomAfInfo *self);
void     cpucom_af_info_delete(CpucomAfInfo *self, uint flags);
int      cpucom_af_info_get_field(CpucomAfInfo *self, int field_idx);
uint32_t cpucom_af_info_has_field(CpucomAfInfo *self, int field_idx);
void     cpucom_af_info_copy_out(CpucomAfInfo *self, void *dst);
uint8_t *cpucom_af_info_data_ptr(CpucomAfInfo *self);
uint8_t  cpucom_af_info_mask_byte(CpucomAfInfo *self, int offset, uint8_t mask);
bool     cpucom_af_info_test_bits(CpucomAfInfo *self, int offset, uint8_t mask);
void     cpucom_af_info_copy_in(CpucomAfInfo *self, const void *src);

#endif /* CPUCOM_AF_INFO_H */
