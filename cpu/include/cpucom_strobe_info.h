/* ---------------------------------------------------------------------------
 * cpucom_strobe_info.h — CpucomStrobeInfo (cls_105a6ef4, 0x20 B, 10 methods)
 *
 * Companion CPUCOM Packet 'G'/'I' (STROBE INFO, 27-byte payload + 11-byte delta scatter)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_STROBE_INFO_H
#define CPUCOM_STROBE_INFO_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomStrobeInfo {
  const vtbl_entry *vtable;          /* +0x00: cls_105a6ef4 */
  uint8_t           data[27];      /* +0x04: packet payload (27 bytes) */
  uint8_t           _pad[1];
} CpucomStrobeInfo;

typedef char _cpucom_strobe_info_size_check[(sizeof(CpucomStrobeInfo) == 0x20) ? 1 : -1];
typedef char _cpucom_strobe_info_off_data_check[(offsetof(CpucomStrobeInfo, data) == 0x04) ? 1 : -1];

CpucomStrobeInfo *cpucom_strobe_info_new(CpucomStrobeInfo *self);
void     cpucom_strobe_info_delete(CpucomStrobeInfo *self, uint flags);
int      cpucom_strobe_info_get_field(CpucomStrobeInfo *self, int field_idx);
uint32_t cpucom_strobe_info_has_field(CpucomStrobeInfo *self, int field_idx);
void     cpucom_strobe_info_apply_delta(CpucomStrobeInfo *self, const void *src);
void     cpucom_strobe_info_copy_out(CpucomStrobeInfo *self, void *dst);
uint8_t *cpucom_strobe_info_data_ptr(CpucomStrobeInfo *self);
uint8_t  cpucom_strobe_info_mask_byte(CpucomStrobeInfo *self, int offset, uint8_t mask);
bool     cpucom_strobe_info_test_bits(CpucomStrobeInfo *self, int offset, uint8_t mask);
void     cpucom_strobe_info_copy_in(CpucomStrobeInfo *self, const void *src);

#endif /* CPUCOM_STROBE_INFO_H */
