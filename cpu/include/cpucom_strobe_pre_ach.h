/* ---------------------------------------------------------------------------
 * cpucom_strobe_pre_ach.h — CpucomStrobePreAch (DAT_105a6dd4, 0x14 B, 9 methods)
 *
 * Companion CPUCOM Packet 'K' (STROBE PRE-ACH RAMDUMP, 16-byte raw payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_STROBE_PRE_ACH_H
#define CPUCOM_STROBE_PRE_ACH_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomStrobePreAch {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6dd4 */
  uint8_t           data[16];      /* +0x04: packet payload (16 bytes) */
} CpucomStrobePreAch;

typedef char _cpucom_strobe_pre_ach_size_check[(sizeof(CpucomStrobePreAch) == 0x14) ? 1 : -1];
typedef char _cpucom_strobe_pre_ach_off_data_check[(offsetof(CpucomStrobePreAch, data) == 0x04) ? 1 : -1];

CpucomStrobePreAch *cpucom_strobe_pre_ach_new(CpucomStrobePreAch *self);
void     cpucom_strobe_pre_ach_delete(CpucomStrobePreAch *self, uint flags);
uint8_t  cpucom_strobe_pre_ach_get_field(CpucomStrobePreAch *self, int index);
bool     cpucom_strobe_pre_ach_has_field(CpucomStrobePreAch *self, int index);
void     cpucom_strobe_pre_ach_copy_out(CpucomStrobePreAch *self, void *dst);
uint8_t *cpucom_strobe_pre_ach_data_ptr(CpucomStrobePreAch *self);
uint8_t  cpucom_strobe_pre_ach_mask_byte(CpucomStrobePreAch *self, int offset, uint8_t mask);
bool     cpucom_strobe_pre_ach_test_bits(CpucomStrobePreAch *self, int offset, uint8_t mask);
void     cpucom_strobe_pre_ach_copy_in(CpucomStrobePreAch *self, const void *src);

#endif /* CPUCOM_STROBE_PRE_ACH_H */
