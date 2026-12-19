/* ---------------------------------------------------------------------------
 * cpucom_ae_info.h — CpucomAeInfo (DAT_105a6abc, 0x14 B, 14 methods)
 *
 * Companion CPUCOM Packet 'C' (AE INFO, 16-byte payload + 5 APEX getters: TVD/AVD/SVD/XVD/AEB_XVD)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_AE_INFO_H
#define CPUCOM_AE_INFO_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomAeInfo {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6abc */
  uint8_t           data[16];      /* +0x04: packet payload (16 bytes) */
} CpucomAeInfo;

typedef char _cpucom_ae_info_size_check[(sizeof(CpucomAeInfo) == 0x14) ? 1 : -1];
typedef char _cpucom_ae_info_off_data_check[(offsetof(CpucomAeInfo, data) == 0x04) ? 1 : -1];

CpucomAeInfo *cpucom_ae_info_new(CpucomAeInfo *self);
void     cpucom_ae_info_delete(CpucomAeInfo *self, uint flags);
int      cpucom_ae_info_get_field(CpucomAeInfo *self, int field_idx);
bool     cpucom_ae_info_has_field(CpucomAeInfo *self, int field_idx);
uint8_t  cpucom_ae_get_tvd(CpucomAeInfo *self);
uint8_t  cpucom_ae_get_avd(CpucomAeInfo *self);
uint8_t  cpucom_ae_get_svd(CpucomAeInfo *self);
uint8_t  cpucom_ae_get_xvd(CpucomAeInfo *self);
uint8_t  cpucom_ae_get_aeb_xvd(CpucomAeInfo *self);
void     cpucom_ae_info_copy_out(CpucomAeInfo *self, void *dst);
uint8_t *cpucom_ae_info_data_ptr(CpucomAeInfo *self);
uint8_t  cpucom_ae_info_mask_byte(CpucomAeInfo *self, int offset, uint8_t mask);
bool     cpucom_ae_info_test_bits(CpucomAeInfo *self, int offset, uint8_t mask);
void     cpucom_ae_info_copy_in(CpucomAeInfo *self, const void *src);

#endif /* CPUCOM_AE_INFO_H */
