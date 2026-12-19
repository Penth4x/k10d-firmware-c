/* ---------------------------------------------------------------------------
 * cpucom_lens_info.h — CpucomLensInfo (DAT_105a6cfc, 0x4c B, 10 methods)
 *
 * Companion CPUCOM Packet 'F'/'H' (LENS INFO, 69-byte payload + 11-byte delta scatter)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_LENS_INFO_H
#define CPUCOM_LENS_INFO_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomLensInfo {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6cfc */
  uint8_t           data[69];      /* +0x04: packet payload (69 bytes) */
  uint8_t           _pad[3];
} CpucomLensInfo;

typedef char _cpucom_lens_info_size_check[(sizeof(CpucomLensInfo) == 0x4c) ? 1 : -1];
typedef char _cpucom_lens_info_off_data_check[(offsetof(CpucomLensInfo, data) == 0x04) ? 1 : -1];

CpucomLensInfo *cpucom_lens_info_new(CpucomLensInfo *self);
uint32_t cpucom_lens_info_delete(CpucomLensInfo *self, uint flags);
int      cpucom_lens_info_get_field(CpucomLensInfo *self, int field_idx);
uint32_t cpucom_lens_info_has_field(CpucomLensInfo *self, int field_idx);
void     cpucom_lens_info_apply_delta(CpucomLensInfo *self, const void *delta_src);
void     cpucom_lens_info_copy_out(CpucomLensInfo *self, void *dst);
uint8_t *cpucom_lens_info_data_ptr(CpucomLensInfo *self);
uint8_t  cpucom_lens_info_mask_byte(CpucomLensInfo *self, int offset, uint8_t mask);
bool     cpucom_lens_info_test_bits(CpucomLensInfo *self, int offset, uint8_t mask);
void     cpucom_lens_info_copy_in(CpucomLensInfo *self, const void *src);

#endif /* CPUCOM_LENS_INFO_H */
